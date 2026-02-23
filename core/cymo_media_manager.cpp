//Gilles Cadet (August 2009)

#include "cymo_media_manager.h"
#include "cymo_media_manager_private.h"

#include "cymo_common_image.h"
#include "cymo_media_pool.h"
#include "cymo_memory_manager.h"
#include "cymo_ogg_clip.h"
#include "cymo_switch_clip.h"
#include "cymo_switch_image.h"
#include "cymo_system.h"

#include "assert.h"

using namespace CYMO;

//MediaThread

MediaThread::MediaThread(MediaScheduler *scheduler) : JobThread(scheduler),
_media_pool(NULL)
{
}

void MediaThread::clear_data()
{
	delete _media_pool;
}

void MediaThread::init_data()
{
	_media_pool = new MediaPool;
}

//MediaManager

template<>
MediaManager *Singleton<MediaManager>::_instance = NULL;

MediaManager::MediaManager() :
_scheduler(new MediaScheduler),
_global_media_pool(new MediaPool)
{
	_ma = MemoryManager::instance()->create_memory_allocator("POOL", "MediaClip");
}

MediaManager::~MediaManager()
{	
	_listeners.clear();
	for (int i = 0; i < _clips.size(); i++)
		delete _clips[i];
	for (int i = 0; i < _images.size(); i++)
		delete _images[i];
	delete _scheduler;
	delete _global_media_pool;
	MemoryManager::instance()->destroy_memory_allocator(_ma);
}

MediaClip *MediaManager::create_media_clip(const QString &type_name, bool need_audio, bool need_video)
{
	Q_ASSERT_X(need_audio || need_video, "MediaManager::create_media_clip", "no media needed");
	MediaClip *clip = NULL;
	if (type_name == "OGG") 
		clip = new OggClip("OGG", need_audio, need_video);
	else if (type_name == "SWITCH") 
		clip = new SwitchClip("SWITCH", need_audio, need_video);
	if (clip) {
		clip->_manager = this;		
		_clips.append(clip);		
		for (QSet<MediaManagerListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
			(*it)->new_media_clip(type_name, clip);
	}
	return clip;
}

void MediaManager::destroy_media_clip(MediaClip *clip)
{
	const int id = _clips.indexOf(clip);
	if (id >= 0) {
		_clips.remove(id);
		delete clip;
	}
}

MediaImage *MediaManager::create_media_image(const QString &image_type)
{
	MediaImage *image = NULL;
	if (image_type == "COMMON") 
		image = new CommonImage("COMMON");
	else if (image_type == "SWITCH") 
		image = new SwitchImage("SWITCH");
	if (image) {
		_images.append(image);
		for (QSet<MediaManagerListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
			(*it)->new_media_image(image_type, image);
	}
	return image;
}

void MediaManager::destroy_media_image(MediaImage *image)
{
	const int id = _images.indexOf(image);
	if (id >= 0) {
		_images.remove(id);
		delete image;
	}
}

void MediaManager::_change_media_clip_status(MediaClip *clip, MediaClipStatus new_status)
{
	_scheduler->change_job_status(clip, new_status);
}

void MediaManager::_change_media_image_status(MediaImage *image, MediaImageStatus new_status)
{
	_scheduler->change_job_status(image, new_status);
}

MediaPool *MediaManager::get_thread_media_pool(JobThread *job_thread)
{
	return static_cast<MediaThread *>(job_thread)->_media_pool;
}

MediaPool *MediaManager::get_global_media_pool()
{
	return _global_media_pool;
}

void MediaManager::add_listener(MediaManagerListener *listener)
{
	_listeners.insert(listener);
}

void MediaManager::remove_listener(MediaManagerListener *listener)
{
	_listeners.remove(listener);
}

void MediaManager::get_scheduler_stats(JobSchedulerStats &stats)
{
	return _scheduler->get_stats(stats);
}