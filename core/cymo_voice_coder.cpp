//Gilles Cadet (November 2009)

#include "cymo_voice_coder.h"

#include "cymo_key_value_list.h"
#include "cymo_codec_manager.h"
#include "cymo_audio_codec.h"
#include "cymo_media.h"
#include "cymo_media_pool.h"

using namespace CYMO;

//VoiceCoder

VoiceCoder::VoiceCoder() : 
_audio_coder(NULL),
_audio_preprocessor(NULL),
_initialised(false),
_media_pool(new MediaPool)
{
}

VoiceCoder::~VoiceCoder()
{
	if (_initialised) {		
		clear_buffer();
		_must_stop = true;
		wait(1000);
		CodecManager::instance()->destroy_audio_coder(_audio_coder);
		if (_audio_preprocessor)
			CodecManager::instance()->destroy_audio_preprocessor(_audio_preprocessor);
	}
	delete _media_pool;
}

int VoiceCoder::captured_count() const
{
	return _captured_sounds.size();
}

int VoiceCoder::coded_count() const
{
	return _coded_sounds.size();
}

void VoiceCoder::clear_buffer()
{
	QMutexLocker l(&_mutex_clear);
	while (!_captured_sounds.isEmpty())
		_captured_sounds.dequeue()->_release();
	while (!_coded_sounds.isEmpty())
		_coded_sounds.dequeue()->_release();
}

MediaSound16 *VoiceCoder::get_empty_sound_to_capture(size_t sample_pos)
{
	if (!_initialised)
		return NULL;	
	return _media_pool->get_sound16(_audio_coder->format().channel_count(), _audio_coder->format().rate(), sample_pos);
}

void VoiceCoder::encode_sound(MediaSound16 *sound)
{	
	if (!_initialised)
		return;
	QMutexLocker l(&_mutex_captured);
	_captured_sounds.enqueue(sound);
}

void VoiceCoder::release_empty_sound_to_capture(MediaSound16 *captured_sound)
{
	captured_sound->_release();
}

MediaCompressedSound *VoiceCoder::get_next_coded_sound()
{
	if (!_initialised)
		return NULL;
	QMutexLocker l(&_mutex_coded);
	if (!_coded_sounds.isEmpty())
		return _coded_sounds.dequeue();
	return NULL;
}

void VoiceCoder::release_coded_sound(MediaCompressedSound *coded_sound)
{
	coded_sound->_release();
}

void VoiceCoder::run()
{
	while (!_must_stop) {
		QMutexLocker l(&_mutex_clear);
		//get sound to process
		MediaSound16 *_captured_sound = NULL;
		_mutex_captured.lock();
		if (!_captured_sounds.isEmpty())
			_captured_sound = _captured_sounds.dequeue();
		_mutex_captured.unlock();
		if (!_captured_sound) { //nothing to do: wait a little time
			msleep(10); //half of 20 ms which is speex frame duration
			continue;
		}
		Q_ASSERT_X(_captured_sound->pcm().size() == _audio_coder->frame_size(), "VoiceCoder::run", "bad frame size");
		//preprocess sound
		if (_audio_preprocessor) {
			if (!_audio_preprocessor->preprocess(_captured_sound)) { //no voice activity
				_captured_sound->_release();
				continue;
			}
		}
		//process sound
		MediaCompressedSound *compressed_sound = static_cast<MediaCompressedSound *>(_media_pool->get_sound8(_audio_coder->format().channel_count(), _audio_coder->format().rate(), _captured_sound->sample_pos()));
		const int encoded_size = _audio_coder->encode(_captured_sound, compressed_sound);				
		_captured_sound->_release();
		//enqueue coded sound
		if (encoded_size > 0) {
			_mutex_coded.lock();
			_coded_sounds.enqueue(compressed_sound);
			_mutex_coded.unlock();
		}
	}	
}

bool VoiceCoder::initialise(const QString &audio_codec, const KeyValueList &keys)
{
	if (_initialised)
		return true;
	_audio_coder = CodecManager::instance()->create_audio_coder(audio_codec, keys);
	if (!_audio_coder)
		return false;
	//_audio_coder->set_property("DTX", "1");	
	_audio_coder->set_property("VBR", "1");	
	KeyValueList params;
	params.insert("rate", qNum(_audio_coder->format().rate()));
	params.insert("frame_size", qNum(_audio_coder->frame_size()));
	_audio_preprocessor = CodecManager::instance()->create_audio_preprocessor(audio_codec, params);
	if (_audio_preprocessor) {
		//_audio_preprocessor->set_property("AGC", "1");
		//_audio_preprocessor->set_property("VAD", "1");
		//_audio_preprocessor->set_property("VAD2", "1");
		_audio_preprocessor->set_property("denoise", "1");
		_audio_preprocessor->set_property("echo_residual_suppresssion", "1");
	}
	_must_stop = false;
	start();
	_initialised = true;
	return true;
}

int VoiceCoder::frame_size() const
{
	if (!_initialised)
		return 0;
	return _audio_coder->frame_size();
}

AudioFormat VoiceCoder::format() const
{
	if (!_initialised)
		return AudioFormat();
	return _audio_coder->format();
}