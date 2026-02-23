//Gilles Cadet (November 2009)

#include "cymo_codec_manager.h"
#include "cymo_audio_codec.h"
#include "cymo_speex_codec.h"

using namespace CYMO;

//CodecManager

template<>
CodecManager *Singleton<CodecManager>::_instance = NULL;

CodecManager::CodecManager()
{
}

CodecManager::~CodecManager()
{
	for (int i = 0; i < _codecs.size(); i++)
		delete _codecs[i];
}

AudioCoder *CodecManager::create_audio_coder(const QString &name, const KeyValueList &keys)
{
	if (name == "SPEEX") {
		SpeexCoder *audio_coder = new SpeexCoder("Speex Coder");
		if (!audio_coder->_initialise(keys)) {
			delete audio_coder;
			return NULL;
		}
		_codecs.append(audio_coder);
		return audio_coder;
	}
	return NULL;	
}

AudioDecoder *CodecManager::create_audio_decoder(const QString &name, const KeyValueList &keys)
{
	if (name == "SPEEX") {
		SpeexDecoder *audio_decoder = new SpeexDecoder("Speex Decoder");
		if (!audio_decoder->_initialise(keys)) {
			delete audio_decoder;
			return NULL;
		}
		_codecs.append(audio_decoder);
		return audio_decoder;
	}
	return NULL;	
}

AudioPreprocessor *CodecManager::create_audio_preprocessor(const QString &name, const KeyValueList &keys)
{
	if (name == "SPEEX") {
		SpeexPreprocessor *audio_preprocessor = new SpeexPreprocessor("Speex Processor");
		if (!audio_preprocessor->_initialise(keys)) {
			delete audio_preprocessor;
			return NULL;
		}
		_codecs.append(audio_preprocessor);
		return audio_preprocessor;
	}
	return NULL;	
}

void CodecManager::destroy_audio_coder(AudioCoder *audio_coder)
{
	const int index = _codecs.indexOf(audio_coder);
	if (index >= 0) {
		_codecs.remove(index);
		delete audio_coder;
	}
}

void CodecManager::destroy_audio_decoder(AudioDecoder *audio_decoder)
{
	const int index = _codecs.indexOf(audio_decoder);
	if (index >= 0) {
		_codecs.remove(index);
		delete audio_decoder;
	}
}

void CodecManager::destroy_audio_preprocessor(AudioPreprocessor *audio_preprocessor)
{
	const int index = _codecs.indexOf(audio_preprocessor);
	if (index >= 0) {
		_codecs.remove(index);
		delete audio_preprocessor;
	}
}