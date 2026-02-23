//Gilles Cadet (November 2009)

#ifndef CYMO_VOICE_CHANNEL_H
#define CYMO_VOICE_CHANNEL_H

#include "cymo_core.h"

#include "cymo_audio_format.h"
#include "cymo_average_number.h"
#include "cymo_key_value_list.h"
#include "cymo_voice_jitter_filter.h"
#include "cymo_voice_time_synchronizer.h"

namespace CYMO
{

	class MediaSound16;
	class SoundPlayer;
	class VoiceDecoder;
	class VoiceService;

	//VoiceChannel
	class VoiceChannel
	{
	public:
		VoiceChannel(VoiceService *service, AudioFormat audio_format, int from_peer_id);
		~VoiceChannel();		

	public:
		int from_peer_id() const { return _from_peer_id; }
		int last_reception_time() const { return _last_reception_time; }

	public:
		void add_sound_data(int talk_id, int timestamp, const QByteArray &sound_data);
		void get_statistics(KeyValueList &stats);
		bool initialise(const QString codec, KeyValueList params);		
		void mute();
		void unmute();
		void update(float elapsed_time);

	private:
		void _clear();
		bool _is_talk_valid(int talk_id, int timestamp, int size);
		void _play(MediaSound16 *sound);

	private:			
		VoiceService *_service;
		AudioFormat _audio_format;
		int _from_peer_id;
		VoiceJitterFilter _jitter_filter;
		int _last_reception_time;
		int _last_talk_id;
		int _last_timestamp;
		VoiceTimeSynchronizer _time_synchronizer;		
		VoiceDecoder *_voice_decoder;
		SoundPlayer *_voice_player;		
		AverageNumber<int, int, 10> ave_jitter;
		AverageNumber<int, int, 10> ave_jitter_threasold;
		AverageNumber<int, int, 10> ave_player_buffer;
		AverageNumberOverTime<int, int, 1000> ave_recv_bps;
		int recv_count;
		int reject_count;
	};

}

#endif //CYMO_VOICE_CHANNEL_H