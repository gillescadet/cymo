//Gilles Cadet (November 2009)

#ifndef CYMO_SPEEX_CODEC_H
#define CYMO_SPEEX_CODEC_H

#include "cymo_core.h"

#include "cymo_audio_codec.h"
#include "cymo_key_value_list.h"

namespace CYMO
{

	class SpeexCoderImpl;
	class SpeexDecoderImpl;
	class SpeexPreprocessorImpl;

	//SpeexCoder
	class SpeexCoder : public AudioCoder
	{
	public: //oveeriden from AudioCoder
		int encode(const MediaSound16 *in_sound, MediaCompressedSound *out_sound);

	public: //overriden from Codec
		int frame_size() const;
		QString get_property(const QString &property) const;		
		bool set_property(const QString &property, const QString &value);

	protected:
		SpeexCoder(const QString &name);
		virtual ~SpeexCoder();

	private:
		bool _initialise(const KeyValueList &keys);

	private:
		bool _initialised;
		SpeexCoderImpl *_d;

		friend class CodecManager;
	};

	//SpeexDecoder
	class SpeexDecoder : public AudioDecoder
	{
	public: //overriden from AudioDecoder
		int decode(const MediaCompressedSound *in_sound, MediaSound16 *out_sound);

	public: //overriden from Codec
		int frame_size() const;
		QString get_property(const QString &property) const;
		bool set_property(const QString &property, const QString &value);

	protected:
		SpeexDecoder(const QString &name);
		virtual ~SpeexDecoder();

	private:
		bool _initialise(const KeyValueList &keys);

	private:
		bool _initialised;
		SpeexDecoderImpl *_d;

		friend class CodecManager;
	};

	//SpeexPreprocessor
	class SpeexPreprocessor : public AudioPreprocessor
	{
	public: //overriden from AudioPreprocessor
		bool preprocess(MediaSound16 *inout_sound);
		void suppress_echo(const MediaSound16 *captured_sound, const MediaSound16 *played_sound, MediaSound16 *filtered_sound);

	public: //overriden from Codec
		int frame_size() const;
		QString get_property(const QString &property) const;
		bool set_property(const QString &property, const QString &value);

	protected:
		SpeexPreprocessor(const QString &name);
		virtual ~SpeexPreprocessor();

	private:
		bool _initialise(const KeyValueList &keys);

	private:
		bool _initialised;
		int _frame_size;
		SpeexPreprocessorImpl *_d;
		QSet<QString> _activities;

		friend class CodecManager;
	};

};

#endif //CYMO_SPEEX_CODEC_H