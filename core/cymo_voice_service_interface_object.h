//Gilles Cadet (December 2009)

#ifndef CYMO_VOICE_SERVICE_INTERFACE_OBJECT_H
#define CYMO_VOICE_SERVICE_INTERFACE_OBJECT_H

#include "cymo_core.h"

#include "cymo_service.h"
#include "cymo_voice_service.h"

namespace CYMO
{

	//VoiceServiceInterfaceObject
	class VoiceServiceInterfaceObject : public ServiceInterfaceObject, public VoiceServiceInterface 
	{

		Q_OBJECT

	public:
		VoiceServiceInterfaceObject(VoiceService *service) : _service(service)
		{
			CYMO_SERVICE_CONNECT_METHOD(set_audio_clip(MediaClip *));
			CYMO_SERVICE_CONNECT_METHOD(start_talk_to(int, bool));
			CYMO_SERVICE_CONNECT_METHOD(stop_talk_to());
		}

	public: //ovveridden from VoiceServiceInterface
		int frame_size() const
		{
			return _service->frame_size();
		}

		bool is_talking() const
		{
			return _service->is_talking();
		}

		void set_audio_clip(MediaClip *audio_clip)
		{
			emit _set_audio_clip(audio_clip);
		}

		void start_talk_to(int peer_id, bool use_audioclip_as_playback = false)
		{
			emit _start_talk_to(peer_id, use_audioclip_as_playback);
		}

		void stop_talk_to()
		{
			emit _stop_talk_to();
		}

	signals:
		void _set_audio_clip(MediaClip *audio_clip);
		void _start_talk_to(int peer_id, bool use_audioclip_as_playback = false);
		void _stop_talk_to();

	private:
		VoiceService *_service;

	};

}

#endif //CYMO_VOICE_SERVICE_INTERFACE_OBJECT_H