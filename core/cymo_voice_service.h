//Gilles Cadet (November 2009)

#ifndef CYMO_VOICE_SERVICE_H
#define CYMO_VOICE_SERVICE_H

#include "cymo_core.h"

#include "cymo_audio_format.h"
#include "cymo_average_number.h"
#include "cymo_service.h"
#include "cymo_event.h"
#include "cymo_voice_service_interface.h"

#include <QHash>
#include <QTime>

namespace CYMO
{

	class MediaSound16;
	class NetClientMessenger;
	class SoundCapture;
	class SoundPlayer;
	class VoiceChannel;
	class VoiceCoder;
	class VoiceDecoder;
	class VoiceServiceWrapper;
	class World;

	//VoiceService
	class CYMO_CORE_API VoiceService : public Service, public VoiceServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		VoiceServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:
		VoiceService(const QString &name);
		virtual ~VoiceService();

	private: //overriden from VoiceServiceInterface
		int frame_size();
		bool is_talking();
		void set_audio_clip(MediaClip *audio_clip) { _audio_clip = audio_clip; }
		void start_talk_to(NetGroupID group_id, bool use_helmet = false, bool use_audioclip_as_playback = false);
		void stop_talk_to();

	private:
		void _on_play(MediaSound16 *sound);

	private:
		void _clear();

	private:		
		VoiceServiceWrapper *_wrapper;
		MediaClip *_audio_clip;
		MediaClip *_audio_playback;
		QString _codec;
		EventType _event_talk_type;
		bool _first_send;
		AudioFormat _format;
		bool _initialised;
		NetClientMessenger *_net_messenger;
		KeyValueList _params;
		bool _started;
		int _talk_id;
		bool _talk_started;
		NetGroupID _to_group_id;
		bool _use_playback;
		SoundCapture *_voice_capture;
		QList<VoiceChannel *> _voice_channels;
		QHash<int, VoiceChannel *> _voice_ids;		
		VoiceCoder *_voice_coder;
		VoiceDecoder *_voice_decoder;
		AverageNumberOverTime<int, int, 1000> ave_send_bps;	
		bool _use_helmet;
		float _lower_sound_time;
		
		friend class ServiceManager;
		friend class VoiceChannel;
		friend class VoiceServiceInterfaceObject;
	};

}

#endif //CYMO_VOICE_SERVICE_H