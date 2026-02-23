//Gilles Cadet (November 2009)

#include "cymo_voice_manager.h"

#include "cymo_voice_coder.h"
#include "cymo_voice_decoder.h"

using namespace CYMO;

//VoiceManager

template<>
VoiceManager *Singleton<VoiceManager>::_instance = NULL;

VoiceManager::VoiceManager()
{
}

VoiceManager::~VoiceManager()
{
	for (int i = 0; i < _voice_coders.size(); i++)
		delete _voice_coders[i];
	for (int i = 0; i < _voice_decoders.size(); i++)
		delete _voice_decoders[i];
}

VoiceCoder *VoiceManager::create_voice_coder()
{
	VoiceCoder *voice_coder = new VoiceCoder();
	_voice_coders.append(voice_coder);
	return voice_coder;
}

VoiceDecoder *VoiceManager::create_voice_decoder()
{
	VoiceDecoder *voice_decoder = new VoiceDecoder();
	_voice_decoders.append(voice_decoder);
	return voice_decoder;
}

void VoiceManager::destroy_voice_coder(VoiceCoder *coder)
{
	const int index = _voice_coders.indexOf(coder);
	if (index >= 0) {
		_voice_coders.remove(index);
		delete coder;
	}
}

void VoiceManager::destroy_voice_decoder(VoiceDecoder *decoder)
{
	const int index = _voice_decoders.indexOf(decoder);
	if (index >= 0) {
		_voice_decoders.remove(index);
		delete decoder;
	}
}