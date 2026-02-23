//Gilles Cadet (November 2009)

#ifndef CYMO_VOICE_COMPONENT_H
#define CYMO_VOICE_COMPONENT_H

#include "cymo_precompiler.h"

#include "cymo_component.h"
#include "cymo_net_game_event.h"

#include <QTime>

namespace CYMO
{

	class SoundCapture;
	class SoundPlayer;
	class VoiceCoder;
	class VoiceDecoder;
	class World;

	//VoiceComponent
	class VoiceComponent : public Component
	{
	public:		
		bool initialise(const KeyValueList &params = KeyValueList());
		void on_net_event(NetGameEvent *game_event);		
		void start();
		bool is_started() const;
		void stop();
		void update(float elapsed_time);

	private:
		VoiceComponent(const QString &name);
		virtual ~VoiceComponent();

	private:
		void _clear();

	private:		
		bool _initialised;
		bool _started;
		unsigned short _incoming_sequence_id;
		SoundCapture *_voice_capture;
		SoundPlayer *_voice_player;
		VoiceCoder *_voice_coder;
		VoiceDecoder *_voice_decoder;
		int _capture_rate;
		int _capture_channel_count;
		int _capture_sample_size;
		NetTime _start_time;
		NetGameEventType _event_talk_type;
		World *_world;

		friend class ComponentManager;
	};

}

#endif //CYMO_VOICE_COMPONENT_H