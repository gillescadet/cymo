//Gilles Cadet (November 2009)

#ifndef CYMO_MEDIA_DECODER_H
#define CYMO_MEDIA_DECODER_H

#include "cymo_core.h"

#include "cymo_audio_format.h"
#include "cymo_key_value_list.h"

#include <QMutex>
#include <QQueue>
#include <QString>
#include <QThread>

namespace CYMO
{

	class AudioDecoder;
	class MediaCompressedSound;
	class MediaPool;
	class MediaSound16;
	
	//VoiceDecoder
	class CYMO_CORE_API VoiceDecoder : public QThread
	{
	public:
		AudioFormat format() const;
		int frame_size() const;

	public:
		void clear_buffer();
		MediaSound16 *get_next_sound_to_play();
		MediaCompressedSound *get_empty_sound_to_decode(size_t sample_pos);
		bool initialise(const QString &audio_codec, const KeyValueList &keys = KeyValueList());
		void decode_sound(MediaCompressedSound *coded_sound);
		void release_sound_to_play(MediaSound16 *decoded_sound);		

	public:
		AudioDecoder *decoder() { return _audio_decoder; }

	private: //overriden fro QThread
		void run();

	private:
		VoiceDecoder();
		virtual ~VoiceDecoder();

	private:
		AudioDecoder *_audio_decoder;		
		QQueue<MediaCompressedSound *> _coded_sounds;
		QQueue<MediaSound16 *> _decoded_sounds;
		QMutex _mutex_clear;
		QMutex _mutex_coded;
		QMutex _mutex_decoded;
		bool _initialised;		
		volatile bool _must_stop;
		MediaPool *_media_pool;
		float _decoded_power;

		friend class VoiceManager;
	};

}

#endif //CYMO_MEDIA_DECODER_H