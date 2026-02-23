//Gilles Cadet (November 2009)

#ifndef CYMO_CODEC_MANAGER_H
#define CYMO_CODEC_MANAGER_H

#include "cymo_core.h"

#include "cymo_key_value_list.h"
#include "cymo_singleton.h"

#include <QString>
#include <QVector>

namespace CYMO
{	
	class AudioCoder;
	class AudioDecoder;
	class AudioPreprocessor;
	class Codec;

	//CodecManager
	class CYMO_CORE_API CodecManager : public Singleton<CodecManager>
	{
	public:
		AudioCoder *create_audio_coder(const QString &name, const KeyValueList &keys = KeyValueList());
		AudioDecoder *create_audio_decoder(const QString &name, const KeyValueList &keys = KeyValueList());
		AudioPreprocessor *create_audio_preprocessor(const QString &name, const KeyValueList &keys);
		void destroy_audio_coder(AudioCoder *audio_coder);
		void destroy_audio_decoder(AudioDecoder *audio_decoder);
		void destroy_audio_preprocessor(AudioPreprocessor *audio_preprocessor);

	private:
		CodecManager();
		virtual ~CodecManager();

	private:
		QVector<Codec *> _codecs;

		friend class Singleton<CodecManager>;

	};
}

#endif //CYMO_CODEC_MANAGER_H