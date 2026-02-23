//Gilles Cadet (October 2009)

#include "cymo_media_pool.h"

#include "cymo_media.h"

using namespace CYMO;

//MediaPool

MediaPool::MediaPool()
{
}

MediaPool::~MediaPool()
{
	for (int i = 0; i < _created_frames.size() ; i++)
		delete _created_frames[i];
	for (int i = 0; i < _created_sounds8.size() ; i++)
		delete _created_sounds8[i];
	for (int i = 0; i < _created_sounds16.size() ; i++)
		delete _created_sounds16[i];
}

MediaFrame *MediaPool::get_transparent_frame(const QSize &size)
{
	return get_frame(size, 1.0f, 0, true);
}

MediaFrame *MediaPool::get_frame(const QSize &size, float rate, size_t frame_pos, bool transparent)
{
	QMutexLocker l(&_mutex);
	MediaFrame *frame;
	if (_free_frames.isEmpty()) {
		frame = new MediaFrame(this, size, rate, frame_pos, transparent);
		_created_frames.append(frame);
	}
	else {
		frame = _free_frames.pop();
		frame->_init(size, rate, frame_pos, transparent);
	}
	return frame;
}

MediaSound8 *MediaPool::get_sound8(int channel_count, float rate, size_t sample_pos)
{
	QMutexLocker l(&_mutex);
	MediaSound8 *sound;
	if (_free_sounds8.isEmpty()) {
		sound = new MediaSound8(this, channel_count, rate, sample_pos);
		_created_sounds8.append(sound);
	}
	else {
		sound = _free_sounds8.pop();
		sound->_init(channel_count, rate, sample_pos);
	}
	return sound;
}

MediaSound16 *MediaPool::get_sound16(int channel_count, float rate, size_t sample_pos)
{
	QMutexLocker l(&_mutex);
	MediaSound16 *sound;
	if (_free_sounds16.isEmpty()) {
		sound = new MediaSound16(this, channel_count, rate, sample_pos);
		_created_sounds16.append(sound);
	}
	else {
		sound = _free_sounds16.pop();
		sound->_init(channel_count, rate, sample_pos);
	}
	return sound;
}

void MediaPool::_release_frame(MediaFrame *frame)
{
	QMutexLocker l(&_mutex);
	frame->_clear();	
	_free_frames.push(frame);
}

void MediaPool::_release_sound8(MediaSound8 *sound)
{
	QMutexLocker l(&_mutex);
	sound->_clear();	
	_free_sounds8.push(sound);
}

void MediaPool::_release_sound16(MediaSound16 *sound)
{
	QMutexLocker l(&_mutex);
	sound->_clear();	
	_free_sounds16.push(sound);
}