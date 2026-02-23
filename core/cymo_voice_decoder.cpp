//Gilles Cadet (November 2009)

#include "cymo_voice_decoder.h"

#include "cymo_key_value_list.h"
#include "cymo_codec_manager.h"
#include "cymo_audio_codec.h"
#include "cymo_media.h"
#include "cymo_media_pool.h"

using namespace CYMO;

//VoiceDecoder

VoiceDecoder::VoiceDecoder() : 
_audio_decoder(NULL),
_initialised(false),
_media_pool(new MediaPool)
{
}

VoiceDecoder::~VoiceDecoder()
{
	if (_initialised) {		
		_must_stop = true;
		wait(1000);
		CodecManager::instance()->destroy_audio_decoder(_audio_decoder);
	}
	delete _media_pool;
}

MediaCompressedSound *VoiceDecoder::get_empty_sound_to_decode(size_t sample_pos)
{
	if (!_initialised)
		return NULL;	
	return static_cast<MediaCompressedSound *>(_media_pool->get_sound8(_audio_decoder->format().channel_count(), _audio_decoder->format().rate(), sample_pos));
}

void VoiceDecoder::clear_buffer()
{
	QMutexLocker l(&_mutex_clear);
	while (!_coded_sounds.isEmpty())
		_coded_sounds.dequeue()->_release();
	while (!_decoded_sounds.isEmpty())
		_decoded_sounds.dequeue()->_release();
}

void VoiceDecoder::decode_sound(MediaCompressedSound *coded_sound)
{	
	if (!_initialised)
		return;
	QMutexLocker l(&_mutex_coded);
	_coded_sounds.enqueue(coded_sound);
}

MediaSound16 *VoiceDecoder::get_next_sound_to_play()
{
	if (!_initialised)
		return NULL;
	QMutexLocker l(&_mutex_decoded);
	if (!_decoded_sounds.isEmpty())
		return _decoded_sounds.dequeue();
	return NULL;
}

void VoiceDecoder::release_sound_to_play(MediaSound16 *decoded_sound)
{
	decoded_sound->_release();
}

void VoiceDecoder::run()
{
	while (!_must_stop) {
		QMutexLocker l(&_mutex_clear);
		//get sound to process
		MediaCompressedSound *_coded_sound = NULL;
		_mutex_coded.lock();
		if (!_coded_sounds.isEmpty())
			_coded_sound = _coded_sounds.dequeue();
		_mutex_coded.unlock();
		if (!_coded_sound) { //nothing to do: wait a little time
			msleep(10); //half of 20 ms which is speex frame duration
			continue;
		}
		//process sound
		MediaSound16 *decoded_sound = _media_pool->get_sound16(_audio_decoder->format().channel_count(), _audio_decoder->format().rate(), _coded_sound->sample_pos());
		_audio_decoder->decode(_coded_sound, decoded_sound);		
		_coded_sound->_release();		
		decoded_sound->compute_power();
		//enqueue coded sound
		_mutex_decoded.lock();
		_decoded_sounds.enqueue(decoded_sound);
		_mutex_decoded.unlock();
	}	
}

bool VoiceDecoder::initialise(const QString &audio_codec, const KeyValueList &keys)
{
	if (_initialised)
		return true;
	_audio_decoder = CodecManager::instance()->create_audio_decoder(audio_codec, keys);
	if (!_audio_decoder)
		return false;
	_audio_decoder->set_property("ENH", "1");	
	_must_stop = false;
	start();
	_initialised = true;
	return true;
}

int VoiceDecoder::frame_size() const
{
	if (!_initialised)
		return 0;
	return _audio_decoder->frame_size();
}

AudioFormat VoiceDecoder::format() const
{
	if (!_initialised)
		return AudioFormat();
	return _audio_decoder->format();
}