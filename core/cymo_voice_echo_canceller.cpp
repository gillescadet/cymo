//Gilles Cadet (November 2009)

#include "cymo_voice_echo_canceller.h"

#include "cymo_audio_codec.h"
#include "cymo_media.h"
#include "cymo_media_pool.h"

using namespace CYMO;

//VoiceEchoCanceller

VoiceEchoCanceller::VoiceEchoCanceller() :
_media_pool(new MediaPool)
{
}

VoiceEchoCanceller::~VoiceEchoCanceller()
{
	delete _media_pool;
}

void VoiceEchoCanceller::add_played_sound(const MediaSound16 &played_sound, int played_timestamp)
{
	//Make a copy
	MediaSound16 *copy_sound = _media_pool->get_sound16(played_sound.channel_count(), played_sound.rate(), played_timestamp);
	copy_sound->copy_data(played_sound);
	_played_sounds.enqueue(copy_sound);
}

void VoiceEchoCanceller::clear()
{
	for (int i = 0; i < _played_sounds.size(); i++)
		_played_sounds[i]->_release();
}

int VoiceEchoCanceller::suppress_echo(MediaSound16 *captured_sound, int captured_timestamp, AudioPreprocessor *audio_preprocessor)
{	
	int suppress_count = 0;
	while (!_played_sounds.isEmpty()) { 
		MediaSound16 *played_sound = _played_sounds.head();
		if (played_sound->sample_pos() + played_sound->sample_count() >= captured_timestamp)
			break;
		_played_sounds.dequeue()->_release(); //too late -> garbage
	}
	for (QQueue<MediaSound16 *>::iterator it = _played_sounds.begin(); it != _played_sounds.end(); ++it) {
		MediaSound16 *played_sound = *it;
		if (played_sound->sample_pos() > captured_timestamp + captured_sound->sample_count()) //too early -> wait for next time
			break;
		//(try to) suppress echo
		MediaSound16 *filtered_sound = _media_pool->get_sound16(captured_sound->channel_count(), captured_sound->rate(), captured_sound->sample_pos());
		audio_preprocessor->suppress_echo(captured_sound, played_sound, filtered_sound);
		captured_sound->copy_data(*filtered_sound);		
		filtered_sound->_release();
		suppress_count++;
		//delete it		
		//_played_sounds.dequeue()->_release();		
	}
	return suppress_count;
}