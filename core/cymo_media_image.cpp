//Gilles Cadet (January 2010)

#include "cymo_media_image.h"

#include "cymo_media_manager.h"

using namespace CYMO;

//MediaImage

MediaImage::MediaImage(const QString &image_type) : Job(MIS_NONE), 
_manager(MediaManager::instance()),
_type_name(image_type) 
{
}
		
MediaImage::~MediaImage() 
{
}

bool MediaImage::is_schedulable() const
{
	return status() & SCHEDULE_STATUS;
}

bool MediaImage::do_one_loop(JobThread *job_thread)
{
	if (_status == MIS_LOADING)
		return process_load(_manager->get_thread_media_pool(job_thread));
	return false;
}

void MediaImage::set_status(MediaImageStatus new_status)
{
	if (new_status != _status)
		_manager->_change_media_image_status(this, new_status);
}