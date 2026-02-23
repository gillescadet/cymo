//Gilles Cadet (November 2009)

#include "cymo_voice_component.h"

#include "cymo_codec_manager.h"
#include "cymo_media.h"
#include "cymo_net_game_event_manager.h"
#include "cymo_sound_capture.h"
#include "cymo_sound_device.h"
#include "cymo_sound_player.h"
#include "cymo_voice_manager.h"
#include "cymo_voice_coder.h"
#include "cymo_voice_decoder.h"
#include "cymo_world.h"

#include <QtDebug>

using namespace CYMO;

VoiceComponent::VoiceComponent(const QString &name) : Component(name),
_initialised(false),
_started(false),
_voice_capture(NULL),
_voice_player(NULL),
_voice_coder(NULL),
_voice_decoder(NULL),
_world(World::instance())
{
}

VoiceComponent::~VoiceComponent()
{
	_clear();
}

void VoiceComponent::_clear()
{
	if (_voice_coder) {
		VoiceManager::instance()->destroy_voice_coder(_voice_coder);
		_voice_coder = NULL;
	}
	if (_voice_decoder) {
		VoiceManager::instance()->destroy_voice_decoder(_voice_decoder);
		_voice_decoder = NULL;
	}	
	if (_voice_capture) {
		SoundDevice::instance()->destroy_sound_capture(_voice_capture);
		_voice_capture = NULL;
	}
	if (_voice_player) {
		SoundDevice::instance()->destroy_sound_player(_voice_player);
		_voice_player = NULL;
	}
}

bool VoiceComponent::initialise(const KeyValueList &params)
{
	if (_initialised)
		return true;
	const QString &codec = params.value("codec", "SPEEX");
	const QString &capture_device = params.value("capture_device", "");
	_capture_rate = params.value("rate", "16000").toInt();
	_capture_channel_count = params.value("channel_count", "1").toInt();
	_capture_sample_size = params.value("sample_size", "2").toInt();
	_voice_coder = VoiceManager::instance()->create_voice_coder();
	if (!_voice_coder || !_voice_coder->initialise(codec, params)) {
		_clear();
		qWarning() << "[VoiceComponent::initialise] unable to initialise audio coder";
		return false;
	}
	_voice_decoder = VoiceManager::instance()->create_voice_decoder();
	if (!_voice_decoder || !_voice_decoder->initialise(codec, params)) {
		_clear();
		qWarning() << "[VoiceComponent::initialise] unable to initialise audio decoder";
		return false;
	}	
	_voice_capture = SoundDevice::instance()->create_sound_capture(capture_device);	
	if (!_voice_capture) {
		_clear();
		qWarning() << "[VoiceComponent::initialise] unable to initialise audio capture";
		return false;
	}
	_voice_player = SoundDevice::instance()->create_sound_player();	
	if (!_voice_player) {
		_clear();
		qWarning() << "[VoiceComponent::initialise] unable to initialise audio player";
		return false;
	}
	_event_talk_type = NetGameEventManager::instance()->get_type("talk");
	_initialised = true;
	return true;
}

void VoiceComponent::on_net_event(NetGameEvent *game_event)
{
	if (!_started)
		return;
	if (game_event->type() == _event_talk_type) {
		const int sequence_id = game_event->params().value("sequence_id", "0").toInt();
		unsigned short skip_message_count = sequence_id - _incoming_sequence_id;
		if (skip_message_count & 0x8000) //underflow
			//ignore
			qWarning() << "[VoiceComponent::on_net_event] : Ignore sequence_id: " + qNum(sequence_id);
		else {
			if (skip_message_count) {
				qWarning() << "[VoiceComponent::on_net_event] : Must skip " + qNum(skip_message_count) + " messages";
				//add blank messages
				int missing_sample_pos = _incoming_sequence_id * _voice_coder->frame_size();
				int last_missing_sample_pos = missing_sample_pos + 100 * _voice_coder->rate() / 1000; //100 ms
				for (int i = 0; i < skip_message_count && missing_sample_pos <= last_missing_sample_pos; missing_sample_pos += _voice_coder->frame_size())
					_voice_decoder->decode_sound(_voice_decoder->get_empty_sound_to_decode(missing_sample_pos));
			}
			_incoming_sequence_id = sequence_id + 1;
			const int sample_pos = sequence_id * _voice_coder->frame_size();
			MediaCompressedSound *sound = _voice_decoder->get_empty_sound_to_decode(sample_pos);
			sound->load(game_event->data());
			_voice_decoder->decode_sound(sound);
		}
	}
}

void VoiceComponent::update(float elapsed_time)
{
	if (!_started)
		return;
	//check captured sound
	MediaSound16 *captured_sound = _voice_coder->get_empty_sound_to_capture(_voice_capture->sample_pos());
	if (_voice_capture->capture(captured_sound, _voice_coder->frame_size()))
		_voice_coder->encode_sound(captured_sound);
	else
		_voice_coder->release_empty_sound_to_capture(captured_sound);
	//check coded sound
	MediaCompressedSound *compressed_sound = _voice_coder->get_next_coded_sound();
	if (compressed_sound) {
		_world->net_send_voice(compressed_sound->sample_pos() / _voice_coder->frame_size(), compressed_sound->save());
		_voice_coder->release_coded_sound(compressed_sound);
	}
	//check decoded sound
	MediaSound16 *sound_to_play = _voice_decoder->get_next_sound_to_play();
	if (sound_to_play) {
		_voice_player->enqueue_and_play(*sound_to_play);
		_voice_decoder->release_sound_to_play(sound_to_play);
	}
}

void VoiceComponent::start()
{
	if (!_initialised || _started)
		return;
	_start_time = _world->net_time();
	_incoming_sequence_id = 0;
	_voice_capture->start(_capture_rate, _capture_channel_count, _capture_sample_size, 0);	
	_started = true;
}

void VoiceComponent::stop()
{
	if (!_initialised || !_started)
		return;
	_voice_capture->stop();
	_started = false;
}

bool VoiceComponent::is_started() const
{
	return _started;
}