//Gilles Cadet (November 2009)

#ifndef CYMO_VOICE_ECHOI_CNACELLER_H
#define CYMO_VOICE_ECHOI_CNACELLER_H

#include "cymo_core.h"

#include <QQueue>

namespace CYMO
{

	class AudioPreprocessor;
	class MediaPool;
	class MediaSound16;

	//EchoCanceller
	class CYMO_CORE_API VoiceEchoCanceller
	{
	public:
		VoiceEchoCanceller();
		virtual ~VoiceEchoCanceller();

	public:	
		void add_played_sound(const MediaSound16 &played_sound, int played_timestamp);
		void clear();
		int suppress_echo(MediaSound16 *captured_sound, int captured_timestamp, AudioPreprocessor *audio_preprocessor);

	private:
		MediaPool *_media_pool;
		QQueue<MediaSound16 *> _played_sounds;
	};

}

#endif //CYMO_VOICE_ECHOI_CNACELLER_H