//Gilles Cadet (January 2010)

#include "cymo_job_thread.h"

#include "cymo_job.h"
#include "cymo_job_scheduler.h"

using namespace CYMO;

//JobThread

JobThread::JobThread(JobScheduler *scheduler) : 
_scheduler(scheduler),
_must_stop(false),
_time_idled(0)
{
}

JobThread::~JobThread()
{
	_must_stop = true;
	wait(1000);
}

void JobThread::run()
{
	init_data();
	while (!_must_stop) {
		Job *job = _scheduler->_get_next_job();
		if (job) {
			job->_status_mutex.lock();
			const bool busy = job->do_one_loop(this);
			job->_status_mutex.unlock();
			_scheduler->_release_job(job, busy);
		}
		else {
			const int idle_time = _scheduler->idle_time();
			_time_idled += idle_time;
			msleep(idle_time); //no job to do: release CPU
		}
	}
	clear_data();
}