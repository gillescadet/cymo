//Gilles Cadet (August 2009)

#ifndef CYMO_MEDIA_CLIP_PRIVATE_H
#define CYMO_MEDIA_CLIP_PRIVATE_H

#include "cymo_core.h"

#include "cymo_job_thread.h"
#include "cymo_job_scheduler.h"

namespace CYMO
{

	//MediaThread
	class MediaThread : public JobThread
	{
	public:
		MediaThread(MediaScheduler *scheduler);

	public: //overriden from JobThread
		void clear_data();
		void init_data();

	private:
		MediaPool *_media_pool;

		friend class MediaManager;
	};

	//MediaScheduler
	class MediaScheduler : public JobScheduler
	{
	public:	//overriden from JobScheduler
		JobThread *new_job_thread() { return new MediaThread(this); }

	};

}

#endif //CYMO_MEDIA_MANAGER_PRIVATE_H
