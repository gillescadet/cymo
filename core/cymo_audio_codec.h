//Gilles Cadet (November 2009)

#ifndef CYMO_AUDIO_CODEC_H
#define CYMO_AUDIO_CODEC_H

#include "cymo_core.h"

#include "cymo_audio_format.h"
#include "cymo_codec.h"

namespace CYMO
{

	class MediaCompressedSound;
	class MediaSound16;

	//AudioCodec
	class CYMO_CORE_API AudioCodec : public Codec
	{
	public:
		AudioFormat format() const { return _audio_format; }

	public:		
		virtual int frame_size() const = 0;

	protected:
		AudioCodec(const QString &name) : Codec(name) {}
		virtual ~AudioCodec() {}

	protected:
		AudioFormat _audio_format;

		friend class CodecManager;
	};

	//AudioCoder
	class CYMO_CORE_API AudioCoder : public AudioCodec
	{
	public:
		virtual int encode(const MediaSound16 *in_sound, MediaCompressedSound *out_sound) = 0;

	protected:
		AudioCoder(const QString &name) : AudioCodec(name) {}
		virtual ~AudioCoder() {}

		friend class CodecManager;
	};

	//AudioDecoder
	class CYMO_CORE_API AudioDecoder : public AudioCodec
	{
	public:
		virtual int decode(const MediaCompressedSound *in_sound, MediaSound16 *out_sound) = 0;

	protected:
		AudioDecoder(const QString &name) : AudioCodec(name) {}
		virtual ~AudioDecoder() {}

		friend class CodecManager;
	};

	//AudioPreprocessor
	class CYMO_CORE_API AudioPreprocessor : public AudioCodec
	{
	public:
		virtual bool preprocess(MediaSound16 *inout_sound) = 0;
		virtual void suppress_echo(const MediaSound16 *captured_sound, const MediaSound16 *played_sound, MediaSound16 *filtered_sound) = 0;

	protected:
		AudioPreprocessor(const QString &name) : AudioCodec(name) {}
		virtual ~AudioPreprocessor() {}

		friend class CodecManager;
	};

}

#endif //CYMO_AUDIO_CODEC_H