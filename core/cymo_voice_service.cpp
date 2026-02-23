//Gilles Cadet (November 2009)

#include "cymo_voice_service.h"

#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_audio_codec.h"
#include "cymo_codec_manager.h"
#include "cymo_event_manager.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_client_messenger.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_media.h"
#include "cymo_media_clip.h"
#include "cymo_sound_capture.h"
#include "cymo_sound_device.h"
#include "cymo_voice_channel.h"
#include "cymo_voice_manager.h"
#include "cymo_voice_coder.h"
#include "cymo_system.h"

#include <QtDebug>

#define CYMO_VOICE_SERVICE_OLD_SERVICE					30000
#define CYMO_VOICE_SERVICE_MIN_SOUND_POWER				0.001f
#define CYMO_VOICE_SERVICE_LOWER_SOUND_DURATION			0.250f

namespace CYMO
{

	//VoiceServiceWrapper
	class VoiceServiceWrapper : public VoiceServiceInterface
	{
	public:
		VoiceServiceWrapper(AsynchronousMethodQueue *queue, VoiceService *service) : ami(queue, service) {}

	public:
		int frame_size()
		{
			return ami.invoke(&VoiceServiceInterface::frame_size);
		}
		bool is_talking()
		{
			return ami.invoke(&VoiceServiceInterface::is_talking);
		}
		void set_audio_clip(MediaClip *audio_clip)
		{
			ami.invoke(&VoiceServiceInterface::set_audio_clip, audio_clip);
		}
		void start_talk_to(NetGroupID group_id, bool use_helmet = false, bool use_audioclip_as_playback = false)
		{
			ami.invoke(&VoiceServiceInterface::start_talk_to, group_id, use_helmet, use_audioclip_as_playback);
		}
		void stop_talk_to()
		{
			ami.invoke(&VoiceServiceInterface::stop_talk_to);
		}

	private:
		AsynchronousMethodInvoker<VoiceServiceInterface> ami;
	};

}

using namespace CYMO;

//VoiceService

VoiceService::VoiceService(const QString &name) : Service(name),
_initialised(false),
_started(false),
_voice_capture(NULL),
_talk_id(0),
_talk_started(false),
_use_helmet(false),
_lower_sound_time(-1.0f)
{
	_wrapper = new VoiceServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

VoiceService::~VoiceService()
{
	_clear();
	delete _wrapper;
}

void VoiceService::get_statistics(KeyValueList &stats)
{
	stats.insert("talking", qNum(_talk_started));
	stats.insert("use_helmet", qNum(_use_helmet));
	stats.insert("send_bps", qNum(ave_send_bps.average()));
	for (int i = 0; i < _voice_channels.size(); i++)
		_voice_channels[i]->get_statistics(stats);
}

QStringList VoiceService::accepted_events()
{
	QStringList accepted_events;
	accepted_events.append("talk");
	return accepted_events;
}

void VoiceService::_clear()
{
	if (_voice_coder) {
		VoiceManager::instance()->destroy_voice_coder(_voice_coder);
		_voice_coder = NULL;
	}
	if (_voice_capture) {
		SoundDevice::instance()->destroy_sound_capture(_voice_capture);
		_voice_capture = NULL;
	}
	for (int i = 0; i < _voice_channels.size(); i++)
		delete _voice_channels[i];
	_voice_channels.clear();
	_voice_ids.clear();
}

bool VoiceService::initialise(const KeyValueList &params)
{
	if (_initialised)
		return true;
	_params = params;
	const QString &messenger_class = params.value("messenger_class", "NetMessenger");
	const QString &messenger_object = params.value("messenger_object", "messenger");
	_codec = params.value("codec", "SPEEX");
	const QString &capture_device = params.value("capture_device", "");
	_format = AudioFormat(params.value("rate", "16000").toInt(), params.value("channel_count", "1").toInt(), params.value("sample_size", "2").toInt());
	_net_messenger = NULL;
	NetClass *c = NetClientClassFactory::instance()->get_class(messenger_class);
	if (c)
		_net_messenger = static_cast<NetClientMessenger *>(c->get_object(messenger_object));
	if (!_net_messenger) { //if not alreaady created, try to create
		NetHandle *nh = NetClientHandleFactory::instance()->create_handle("cymo://master/" +  messenger_object + "?class=" + messenger_class);
		if (!nh) {
			_clear();
			qWarning() << "[ChatService::initialise] unable to create messenger handle";
			return false;
		}
		_net_messenger = static_cast<NetClientMessenger *>(nh->object());
		if (!_net_messenger) {
			NetClientHandleFactory::instance()->destroy_handle(nh);		
			_clear();
			qWarning() << "[VoiceService::initialise] unable to get messenger object";
			return false;
		}
	}
	_voice_coder = VoiceManager::instance()->create_voice_coder();
	if (!_voice_coder || !_voice_coder->initialise(_codec, params)) {
		_clear();
		qWarning() << "[VoiceService::initialise] unable to initialise audio coder";
		return false;
	}
	_voice_capture = SoundDevice::instance()->create_sound_capture(capture_device);	
	if (!_voice_capture) {
		_clear();
		qWarning() << "[VoiceService::initialise] unable to initialise audio capture";
		return false;
	}
	_event_talk_type = EventManager::instance()->get_type("talk");
	_initialised = true;
	return true;
}

void VoiceService::event(Event *event)
{
	if (!_started)
		return;
	if (event->type() == _event_talk_type) {
		const int talk_id = event->params().value("talk_id", "0").toInt();		
		const int timestamp = event->params().value("timestamp", "-1").toInt();		
		const int from_peer_id = event->params().value("from_peer_id", "0").toInt();		
		VoiceChannel *voice_channel = _voice_ids.value(from_peer_id);
		if (!voice_channel) {
			voice_channel = new VoiceChannel(this, _format, from_peer_id);
			if (!voice_channel->initialise(_codec, _params)) {
				delete voice_channel;
				qWarning() << "[VoiceService::event] Unable to initialise voice channel for " + qNum(from_peer_id);
				return;
			}
			if (_talk_started && !_use_helmet)
				voice_channel->mute();
			_voice_channels.append(voice_channel);
			_voice_ids.insert(from_peer_id, voice_channel);			
		}
		voice_channel->add_sound_data(talk_id, timestamp, event->data());
	}
}

void VoiceService::update(float elapsed_time)
{
	if (!_started)
		return;
	const int cur_time = sys->elapsed_time();
	if (_talk_started) {
		if (_use_playback) { //play audio clip
			_audio_playback->add_playback_time(elapsed_time);
			MediaSound16 *audio_clip_sound;
			while (audio_clip_sound = _audio_playback->get_next_sound(0.0f, __max(0.010f, __min(0.250f, elapsed_time)))) {
				if (audio_clip_sound) {	
					MediaSound16 *to_capture = _voice_coder->get_empty_sound_to_capture(audio_clip_sound->sample_pos());				
					to_capture->copy_data(*audio_clip_sound);	
					_voice_coder->encode_sound(to_capture);
				}
			}
		}
		else  { //check captured sound
			while (1) {
				MediaSound16 *captured_sound = _voice_coder->get_empty_sound_to_capture(_voice_capture->sample_pos());
				if (_voice_capture->capture(captured_sound, _voice_coder->frame_size()))
					_voice_coder->encode_sound(captured_sound);
				else {
					_voice_coder->release_empty_sound_to_capture(captured_sound);
					break;
				}
			}
		}	
		//check coded sound
		MediaCompressedSound *compressed_sound;
		while (compressed_sound = _voice_coder->get_next_coded_sound()) {
			_net_messenger->send_voice(compressed_sound->to_data(), _talk_id, compressed_sound->sample_pos(), _to_group_id);
			ave_send_bps.add(compressed_sound->byte_count() * 8, cur_time);
			_voice_coder->release_coded_sound(compressed_sound);
		}
	}
	//update voice channels
	for (int i = 0; i < _voice_channels.size(); i++) {
		VoiceChannel *voice_channel = _voice_channels[i];
		if (cur_time - voice_channel->last_reception_time() > CYMO_VOICE_SERVICE_OLD_SERVICE) { //garbage
			_voice_ids.remove(voice_channel->from_peer_id());
			_voice_channels.removeOne(voice_channel);
			delete voice_channel;
		}
		else
			_voice_channels[i]->update(elapsed_time);
	}
	//update lower volume
	if (_lower_sound_time >= 0.0) {
		_lower_sound_time += elapsed_time;
		if (_lower_sound_time >= CYMO_VOICE_SERVICE_LOWER_SOUND_DURATION) {
			_lower_sound_time = -1.0f;
			SoundDevice::instance()->unmute();
		}
	}
}

void VoiceService::start()
{
	if (!_initialised || _started)
		return;	
	if (!_net_messenger->is_voice_channel_opened()) {
		KeyValueList params;
		params.insert("rate", qNum(_format.rate()));
		params.insert("channel_count", qNum(_format.channel_count()));
		params.insert("sample_size", qNum(_format.sample_size()));
		if (!_net_messenger->open_voice_channel(_codec, params))
			return;
	}	
	_started = true;
}

void VoiceService::stop()
{
	if (!_initialised || !_started)
		return;
	if (_talk_started)
		stop_talk_to();
	_voice_coder->clear_buffer();
	_started = false;
}

bool VoiceService::is_started() const
{
	return _started;
}

VoiceServiceInterface *VoiceService::service_interface()
{
	return _started ? _wrapper : NULL;
}

int VoiceService::frame_size() 
{
	if (!_initialised)
		return 0;
	return _voice_coder->frame_size();
}

void VoiceService::start_talk_to(NetGroupID group_id, bool use_helmet, bool use_audioclip_as_playback)
{
	if (!_started || _talk_started)
		return;
	_use_helmet = use_helmet;
	if (!_use_helmet) {
		for (int i = 0; i < _voice_channels.size(); i++)
			_voice_channels[i]->mute();
		SoundDevice::instance()->mute();
	}
	_to_group_id = group_id;
	_use_playback = false;
	_audio_playback = NULL;
	if (use_audioclip_as_playback) {
		if (_audio_clip) {
			_audio_playback = _audio_clip;
			_audio_playback->play();
			_use_playback = true;
		}
	}
	else
		_voice_capture->start(_format.rate(), _format.channel_count(), _format.sample_size(), 0);	
	_first_send = true;
	_talk_started = true;
}

bool VoiceService::is_talking()
{
	return _talk_started;
}

void VoiceService::stop_talk_to()
{
	if (!_started)
		return;
	_talk_started = false;
	if (_audio_playback)
		_audio_playback->stop();
	_voice_capture->stop();
	_voice_coder->clear_buffer();
	_talk_id++;
	if (!_use_helmet) {
		for (int i = 0; i < _voice_channels.size(); i++)
			_voice_channels[i]->unmute();
		SoundDevice::instance()->unmute();
	}
}

void VoiceService::_on_play(MediaSound16 *sound)
{
	if (!_talk_started || _use_helmet) {
		if (sound->power() >= CYMO_VOICE_SERVICE_MIN_SOUND_POWER) {
			_lower_sound_time = 0.0f;
			SoundDevice::instance()->lower();		
		}
	}
}