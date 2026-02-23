//Gilles Cadet (January 2010)

#ifndef CYMO_JOB_H
#define CYMO_JOB_H

#include "cymo_core.h"

#include <QMutex>

namespace CYMO
{

	class JobThread;
	
	//Job
	class CYMO_CORE_API Job
	{
	public:
		Job(int status);
		virtual ~Job();

	public:
		virtual bool do_one_loop(JobThread *job_thread) = 0;
		virtual int idle_time() const;
		virtual bool is_schedulable() const = 0;		

	protected:
		volatile int _status;

	private:
		QMutex _status_mutex;
		volatile bool _processing;		

		friend class JobScheduler;
		friend class JobThread;
	};

}

#endif //CYMO_JOB_H