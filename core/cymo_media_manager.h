//Gilles Cadet (August 2009)

#ifndef CYMO_MEDIA_MANAGER_H
#define CYMO_MEDIA_MANAGER_H

#include "cymo_core.h"

#include "cymo_job_scheduler.h"
#include "cymo_media_clip.h"
#include "cymo_media_image.h"
#include "cymo_singleton.h"

class QString;

#include <QSet>

namespace CYMO
{

	class DataStream;
	class MediaScheduler;	
	class MemoryAllocator;
	class MediaClip;
	class MediaImage;
	class MediaPool;

	//MediaManagerListener
	class CYMO_CORE_API MediaManagerListener
	{
	public:
		virtual void new_media_clip(const QString &type_name, MediaClip *clip) {}
		virtual void new_media_image(const QString &image_type, MediaImage *clip) {}
	};


	//MediaManager
	class CYMO_CORE_API MediaManager : public Singleton<MediaManager>
	{
	public:
		MediaClip *create_media_clip(const QString &type_name, bool need_audio = true, bool need_video = true);
		MediaImage *create_media_image(const QString &image_type);
		void destroy_media_clip(MediaClip *clip);
		void destroy_media_image(MediaImage *image);

	public:
		void add_listener(MediaManagerListener *listener);
		void get_scheduler_stats(JobSchedulerStats &stats);
		void remove_listener(MediaManagerListener *listener);

	public:
		MemoryAllocator *get_memory_allocator() { return _ma; }
		MediaPool *get_global_media_pool();
		MediaPool *get_thread_media_pool(JobThread *job_thread);

	private:
		MediaManager();
		~MediaManager();	
	
	private:
		void _change_media_clip_status(MediaClip *clip, MediaClipStatus new_status);
		void _change_media_image_status(MediaImage *image, MediaImageStatus new_status);

	private:
		MediaScheduler *_scheduler;
		MemoryAllocator *_ma;
		MediaPool *_global_media_pool;
		QVector<MediaClip *> _clips;
		QVector<MediaImage *> _images;
		QSet<MediaManagerListener *> _listeners;

		friend class MediaClip;
		friend class MediaImage;
		friend class Singleton<MediaManager>;
	};
}

#endif //CYMO_MEDIA_MANAGER_H