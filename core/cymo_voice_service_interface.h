//Gilles Cadet (December 2009)

#ifndef CYMO_VOICE_SERVICE_INTERFACE_H
#define CYMO_VOICE_SERVICE_INTERFACE_H

#include "cymo_core.h"

#include "cymo_service.h"

#include "cymo_net_group_id.h"

namespace CYMO
{

	class MediaClip;

	//VoiceServiceInterface
	class CYMO_CORE_API VoiceServiceInterface : public ServiceInterface
	{
	public:
		virtual int frame_size() = 0;
		virtual bool is_talking() = 0;
		virtual void set_audio_clip(MediaClip *audio_clip) = 0;
		virtual void start_talk_to(NetGroupID group_id, bool use_helmet = false, bool use_audioclip_as_playback = false) = 0;
		virtual void stop_talk_to() = 0;
	};

}

#endif //CYMO_VOICE_SERVICE_INTERFACE_H