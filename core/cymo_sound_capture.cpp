//Gilles Cadet (November 2009)

#include "cymo_sound_capture.h"

#include "cymo_media.h"

#if defined(Q_OS_WIN)

#include "al.h"
#include "alc.h"

#else

#include "AL/al.h"
#include "AL/alc.h"

#endif

namespace CYMO
{

	//SoundCaptureData
	class SoundCaptureData
	{
	public:
		SoundCaptureData(const QString &capture_device, int rate, int channel_count, int sample_size) : 
		  _capture_device(capture_device),
			  _max_sample_count(5 * rate * channel_count), //5 seconds
			  _rate(rate),
			  _channel_count(channel_count),
			  _sample_size(sample_size),		
			  _device(NULL),
			  _started(false)
		  {
			  Q_ASSERT_X(sample_size == 2, "SoundCaptureData::SoundCaptureData", "sample size not supported");			  
		  }

		  ~SoundCaptureData()
		  {
			  if (_started) 
				  stop();	
			  alcCaptureCloseDevice(_device);
		  }

		  void _clear_buffer()
		  {
			  //clear buffer			  
			  char buffer[1024 * 2 * 2];
			  while (1) {
				  ALCint sample_count;
				  alcGetIntegerv(_device, ALC_CAPTURE_SAMPLES, 1, &sample_count); 
				  if (!sample_count)
					  break;
				  sample_count = __min(sample_count, 1024);
				  alcCaptureSamples(_device, buffer, sample_count);			  
			  }
		  }

		  bool start()
		  {
			  if (!_open_device())
				  return false;
			  if (_started) 
				  stop();
			  _clear_buffer();
			  alcCaptureStart(_device);
			  _started = true;			  
			  return true;
		  }

		  bool capture(MediaSound16 *sound, int query_sample_count)
		  {	
			  if (!_started) 
				  return false;	
			  Q_ASSERT_X(query_sample_count <= _max_sample_count, "SoundCaptureData::capture", "overflow");
			  //collect max sample count
			  ALCint sample_count;
			  alcGetIntegerv(_device, ALC_CAPTURE_SAMPLES, 1, &sample_count); 
			  if (sample_count < query_sample_count) //no enough samples
				  return false;			  
			  sound->pcm().resize(query_sample_count);
			  alcCaptureSamples(_device, sound->pcm().data(), query_sample_count);			  
			  return true;
		  }

		  void stop()
		  {
			  if (!_started) 
				  return;	
			  alcCaptureStop(_device);
			  _clear_buffer();
			  _started = false;
		  }

		  bool is_compatible(int rate, int channel_count, int sample_size)
		  {
			  return _rate == rate && _channel_count == channel_count && _sample_size == sample_size;
		  }

	private:
		bool _open_device()
		{
			if (_device)
				return true;
			ALenum format;
			if (_sample_size == 1) 
				format = _channel_count == 1 ? AL_FORMAT_MONO8 : AL_FORMAT_STEREO8;
			else 
				format = _channel_count == 1 ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;		
			_device = alcCaptureOpenDevice(_capture_device.toAscii(), _rate, format, _max_sample_count * _sample_size);
			return _device != NULL;
		}

	private:
		const QString _capture_device;
		const int _max_sample_count;
		const int _rate;
		const int _channel_count;
		const int _sample_size;
		ALCdevice *_device;
		size_t _sound_pos;
		bool _started;
	};

}

using namespace CYMO;

//SoundCapture

SoundCapture::SoundCapture(const QString &capture_device) : 
_d(NULL),
_capture_device(capture_device)
{
}

SoundCapture::~SoundCapture()
{
}

bool SoundCapture::capture(MediaSound16 *sound, int query_sample_count)
{
	QMutexLocker l(&_mutex);
	if (!_d)
		return false;
	if (_d->capture(sound, query_sample_count)) {
		_sound_pos += query_sample_count;
		return true;
	}
	return false;
}

void SoundCapture::start(int rate, int channel_count, int sample_size, size_t first_position)
{
	QMutexLocker l(&_mutex);
	if (_d) {
		if (!_d->is_compatible(rate, channel_count, sample_size)) {
			delete _d;
			_d = NULL;
		}
		else 
			_d->stop();
	}
	if (!_d)
		_d = new SoundCaptureData(_capture_device, rate, channel_count, sample_size);
	_sound_pos = first_position;
	_d->start();
}

void SoundCapture::stop()
{
	QMutexLocker l(&_mutex);
	if (_d)
		_d->stop();
}