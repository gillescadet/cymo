//Gilles Cadet (August 2009)

#include "cymo_sound_player.h"
#include "cymo_sound_device.h"
#include "cymo_media.h"

#include <QHash>
#include <QStack>
#include <QtDebug>

#if defined(Q_OS_WIN)

#include "al.h"
#include "alc.h"

#else

#include "AL/al.h"
#include "AL/alc.h"

#endif

//Gilles Cadet (August 2009)
//TODO: to remove
static void qDebug(const QString &str) { qDebug(str.toAscii().data()); }

#define MAX_BUFFER_COUNT 1024

namespace CYMO
{

	//SoundPlayerData
	class SoundPlayerData
	{
	public:
		SoundPlayerData() : 
		  add_sample_offset(0),
			  play_sample_offset(0),
			  rate(0),
			  channel_count(0),
			  sample_size(0)
		  {
			  alGenSources(1, &source);
			  alSourcei(source, AL_BUFFER, NULL); //detach all buffers			
		  }

		  ~SoundPlayerData()
		  {
			  alSourceStop(source);
			  alSourcei(source, AL_BUFFER, NULL); //detach all buffers
			  //destroy all buffers
			  QList<ALuint> all_bids = buffer_ids.keys();
			  for (int i = 0; i < all_bids.size(); i++) {
				  ALuint bid = all_bids[i];
				  alDeleteBuffers(1, &bid);
			  }
			  alDeleteSources(1, &source);
		  }

		  void update_sample_offset(QQueue<size_t> *history)
		  {
			  ALuint buffers[MAX_BUFFER_COUNT];
			  ALint processed_count;
			  alGetSourcei(source, AL_BUFFERS_PROCESSED, &processed_count);
			  if (!processed_count)
				  return;
			  alSourceUnqueueBuffers(source, processed_count, buffers);
			  for (int i = 0; i < processed_count; i++) {
				  ALint size;
				  ALuint bid = buffers[i];
				  alGetBufferi(bid, AL_SIZE, &size);
				  const int sample_count = size / sample_size / channel_count;
				  play_sample_offset += sample_count;
				  free_ids.push(bid);
				  if (history)
					  history->enqueue(buffer_ids[bid]);
			  }
		  }

		  void check_al_error()
		  {
			  //#ifdef _DEBUG
			  ALenum err = alGetError();
			  if (err != AL_NO_ERROR) throw "Audio Error";
			  //#endif
		  }

	public:
		ALuint source;
		QStack<ALuint> free_ids;
		QHash<ALuint, size_t> buffer_ids;
		size_t add_sample_offset;
		size_t play_sample_offset;
		int rate;
		int channel_count;
		int sample_size;
	};

}

using namespace CYMO;

//SoundPlayer

SoundPlayer::SoundPlayer(bool ignore_device_volume) : 
_d(new SoundPlayerData()),
_device_volume(1.0f),
_history(NULL),
_volume(1.0f),
_ignore_device_volume(ignore_device_volume)
{
}

SoundPlayer::~SoundPlayer()
{
	delete _d;
}

void SoundPlayer::stop()
{
	alSourceStop(_d->source);
	_d->update_sample_offset(_history);
	_d->add_sample_offset = 0;
	_d->play_sample_offset = 0;
	_d->rate = 0;
}

void SoundPlayer::pause()
{
	alSourcePause(_d->source);
}

void SoundPlayer::play()
{
	alSourcePlay(_d->source);
}

void SoundPlayer::enqueue_and_play(const MediaSound16 &sound)
{	
	if (!_d->rate) {
		_d->rate = sound.rate();
		_d->channel_count = sound.channel_count();
		_d->sample_size = sound.sample_size();
	}	
	//get a free buffer or create a new one unless max buffer count is reached
	_d->update_sample_offset(_history);
	ALuint buffer; 
	if (!_d->free_ids.isEmpty()) {
		buffer = _d->free_ids.pop();
		_d->buffer_ids[buffer] = sound.sample_pos();
	}
	else if (_d->buffer_ids.size() < MAX_BUFFER_COUNT) {
		alGenBuffers(1, &buffer);
		_d->buffer_ids.insert(buffer, sound.sample_pos());
	}
	else {
		qCritical("[SoundPlayer::enqueue_and_play] max buffer count reached");
		return;
	}
	//fill buffer with pcm data 
	ALenum format;
	if (sound.sample_size() == 1) format = sound.channel_count() == 1 ? AL_FORMAT_MONO8 : AL_FORMAT_STEREO8;
	else format = sound.channel_count() == 1 ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16;
	alBufferData(buffer, format, sound.pcm().data(), sound.pcm().size() * _d->sample_size, _d->rate);
	//enqueue buffer	
	alSourceQueueBuffers(_d->source, 1, &buffer);		
	_d->add_sample_offset += sound.sample_count();
	//play it if not yet done
	ALint state;
	alGetSourcei(_d->source, AL_SOURCE_STATE, &state);
	if (state != AL_PLAYING) 
		alSourcePlay(_d->source);
}

float SoundPlayer::duration()
{
	_d->update_sample_offset(_history);
	return _d->rate ? (_d->add_sample_offset - _d->play_sample_offset) / (float)_d->rate : 0.0f;
}

int SoundPlayer::process()
{
	if (!_history)
		return 0;
	_d->update_sample_offset(_history);
	return _history->size();
}


void SoundPlayer::set_history(QQueue<size_t> *history)
{ 
	_history = history; 
}

float SoundPlayer::position()
{
	_d->update_sample_offset(_history);
#if 0
	ALfloat sec_offset;
	alGetSourcef(_d->source, AL_SEC_OFFSET, &sec_offset);
	return _d->rate ? (sec_offset + _d->sample_offset / (float)_d->rate) : 0.0f;
#else
	return _d->rate ? _d->play_sample_offset / (float)_d->rate : 0.0f;
#endif

}

void SoundPlayer::set_volume(float vol)
{
	vol = __max(vol, 0.0);
	vol = __min(vol, 1.0);
	_volume = vol;
	alSourcef(_d->source, AL_GAIN, _ignore_device_volume ? _volume : _volume * _device_volume);
}

float SoundPlayer::volume()
{
	return _volume;
}

void SoundPlayer::_set_device_volume(float device_volume)
{
	if (_device_volume == device_volume)
		return;
	_device_volume = device_volume;
	set_volume(_volume);
}