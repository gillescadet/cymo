//Gilles Cadet (November 2009)

#include "cymo_voice_channel.h"

#include "cymo_audio_codec.h"
#include "cymo_media.h"
#include "cymo_sound_device.h"
#include "cymo_sound_player.h"
#include "cymo_system.h"
#include "cymo_voice_decoder.h"
#include "cymo_voice_manager.h"
#include "cymo_voice_service.h"

#include <QtDebug>

#define CYMO_VOICE_CHANNEL_OLD_TALK						5000
#define CYMO_VOICE_CHANNEL_MAX_PLAYER_BUFFER_DURATION	300

using namespace CYMO;

//VoiceChannel
VoiceChannel::VoiceChannel(VoiceService *service, AudioFormat audio_format, int from_peer_id) : 
_service(service),
_audio_format(audio_format), 
_last_talk_id(-1), 
_last_timestamp(-1), 
_from_peer_id(from_peer_id), 
_last_reception_time(sys->elapsed_time()),
reject_count(0),
recv_count(0),
_voice_decoder(NULL),
_voice_player(NULL)
{
	_time_synchronizer.reset();
	_jitter_filter.reset(50);
}

VoiceChannel::~VoiceChannel()
{
	_clear();
}

void VoiceChannel::_clear()
{
	if (_voice_player) {
		SoundDevice::instance()->destroy_sound_player(_voice_player);
		_voice_player = NULL;
	}
	if (_voice_decoder) {
		VoiceManager::instance()->destroy_voice_decoder(_voice_decoder);
		_voice_decoder = NULL;
	}	
}

bool VoiceChannel::initialise(const QString codec, KeyValueList params)
{
	_voice_decoder = VoiceManager::instance()->create_voice_decoder();
	if (!_voice_decoder || !_voice_decoder->initialise(codec, params)) {
		_clear();
		qWarning() << "[VoiceChannel::initialise] unable to initialise audio decoder";
		return false;
	}	
	_voice_player = SoundDevice::instance()->create_sound_player(true);	
	if (!_voice_player) {
		_clear();
		qWarning() << "[VoiceChannel::VoiceChannel] unable to create sound player";
		return false;
	}
	return true;
}

void VoiceChannel::add_sound_data(int talk_id, int timestamp, const QByteArray &sound_data) 
{
	if (_is_talk_valid(talk_id, timestamp, sound_data.size())) {
		MediaCompressedSound *sound = _voice_decoder->get_empty_sound_to_decode(timestamp);
		sound->from_data(sound_data);			
		_voice_decoder->decode_sound(sound);		
	}
	else
		reject_count++;
	recv_count++;
}

void VoiceChannel::update(float elapsed_time)
{
	//check decoded sound
	MediaSound16 *sound_to_play;
	while (sound_to_play = _voice_decoder->get_next_sound_to_play()) {
		if (sound_to_play) {
			_service->_on_play(sound_to_play);
			_play(sound_to_play);
			_voice_decoder->release_sound_to_play(sound_to_play);
		}
	}
}

void VoiceChannel::get_statistics(KeyValueList &stats)
{
	QString prefix("Peer" + qNum(_from_peer_id) + "::");
	stats.insert(prefix + "jitter", qNum(ave_jitter.average()));
	stats.insert(prefix + "jitter_threasold", qNum(ave_jitter_threasold.average()));
	stats.insert(prefix + "recv_bps", qNum(ave_recv_bps.average()));
	stats.insert(prefix + "reject_count", qNum(reject_count));
	stats.insert(prefix + "recv_count", qNum(recv_count));
	stats.insert(prefix + "player_buffer", qNum(ave_player_buffer.average()));
}

void VoiceChannel::_play(MediaSound16 *sound)
{
#if 1
	const int buffer_duration = _voice_player->duration() * 1000;
	ave_player_buffer.add(buffer_duration);
	if (buffer_duration > CYMO_VOICE_CHANNEL_MAX_PLAYER_BUFFER_DURATION) //clear buffer
		_voice_player->stop();
#endif
	_voice_player->enqueue_and_play(*sound);
}

bool VoiceChannel::_is_talk_valid(int talk_id, int timestamp, int size)
{
	if (!_voice_player)
		return false;
	const int reception_time = sys->elapsed_time();
	const int delay = reception_time - _last_reception_time;
	_last_reception_time = reception_time;
	if (talk_id != _last_talk_id) {
		_last_timestamp = -1;
		_time_synchronizer.reset();
		_voice_player->stop();
		qDebug() << "[VoiceChannel::is_talk_valid] reset talk id " + qNum(talk_id) + " != " + qNum(_last_talk_id) + 
			", timestamp " + qNum(timestamp);
		_last_talk_id = talk_id;
	}
	else if (delay > CYMO_VOICE_CHANNEL_OLD_TALK) {
		_last_timestamp = -1;
		_time_synchronizer.reset();
		_voice_player->stop();
		qDebug() << "[VoiceChannel::is_talk_valid] reset talk_id " + qNum(talk_id) + " after " + qNum(delay) + " ms";
	}
	else if (timestamp <= _last_timestamp) { //skip unordered sound
		qDebug() << "[VoiceChannel::is_talk_valid] skip timestamp " + qNum(timestamp);				
		return false;
	}			
	_last_timestamp = timestamp;
	const int incoming_time = timestamp * 1000 / _audio_format.rate();				
	_time_synchronizer.synchronize(reception_time, incoming_time);
	const int espected_reception_time = _time_synchronizer.get_espected_reception_time(incoming_time);
	const int jitter = reception_time - espected_reception_time;
	_jitter_filter.update(jitter);
	const int jitter_threasold = _jitter_filter.threasold();
	ave_jitter.add(jitter);
	ave_jitter_threasold.add(jitter_threasold);
	ave_recv_bps.add(size * 8, reception_time);			
	if (jitter > jitter_threasold) { //skip late sound
		_voice_player->stop();		
		return false;
	}
	return true;
}

void VoiceChannel::mute()
{
	if (_voice_player)
		_voice_player->set_volume(0.0f);
}

void VoiceChannel::unmute()
{
	if (_voice_player)
		_voice_player->set_volume(1.0f);
}