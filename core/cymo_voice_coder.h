//Gilles Cadet (November 2009)

#ifndef CYMO_MEDIA_CODER_H
#define CYMO_MEDIA_CODER_H

#include "cymo_core.h"

#include "cymo_audio_format.h"
#include "cymo_key_value_list.h"

#include <QMutex>
#include <QQueue>
#include <QString>
#include <QThread>

namespace CYMO
{

	class AudioCoder;
	class AudioPreprocessor;
	class MediaCompressedSound;
	class MediaPool;
	class MediaSound16;
	
	//VoiceCoder
	class CYMO_CORE_API VoiceCoder : public QThread
	{
	public:
		int captured_count() const;
		int coded_count() const;
		AudioFormat format() const;
		int frame_size() const;

	public:
		void clear_buffer();
		MediaCompressedSound *get_next_coded_sound();
		MediaSound16 *get_empty_sound_to_capture(size_t sample_pos);
		bool initialise(const QString &audio_codec, const KeyValueList &keys = KeyValueList());
		void encode_sound(MediaSound16 *captured_sound);		
		void release_empty_sound_to_capture(MediaSound16 *captured_sound);			
		void release_coded_sound(MediaCompressedSound *coded_sound);		

	public:
		AudioCoder *coder() { return _audio_coder; }
		AudioPreprocessor *preprocessor() { return _audio_preprocessor; }

	private: //overriden fro QThread
		void run();

	private:
		VoiceCoder();
		virtual ~VoiceCoder();

	private:
		AudioCoder *_audio_coder;
		AudioPreprocessor *_audio_preprocessor;
		QQueue<MediaSound16 *> _captured_sounds;
		QQueue<MediaCompressedSound *> _coded_sounds;
		QMutex _mutex_clear;
		QMutex _mutex_captured;
		QMutex _mutex_coded;
		bool _initialised;		
		volatile bool _must_stop;
		MediaPool *_media_pool;				

		friend class VoiceManager;
	};

}

#endif //CYMO_MEDIA_CODER_H