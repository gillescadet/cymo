//Gilles Cadet (January 2010)

#include "cymo_job_scheduler.h"

#include "cymo_job.h"
#include "cymo_job_thread.h"
#include "cymo_system.h"

using namespace CYMO;

//JobScheduler

JobScheduler::JobScheduler() : 
_scheduled_job_count(0)
{
	_stats.clear();	
}

JobScheduler::~JobScheduler()
{
	for (int i = 0; i < _threads.size(); i++)
		delete _threads[i];
}

int JobScheduler::idle_time() const
{
	return 10;
}

JobThread *JobScheduler::new_job_thread()
{
	return new JobThread(this);
}

void JobScheduler::_schedule_job(Job *job)
{
	QMutexLocker l(&_mutex);
	if (job->_processing)
		return; //already added
	job->_processing = true;
	_scheduled_job_count++;
	_insert_job(job, true);
	if (_threads.size() < qMin(_scheduled_job_count, QThread::idealThreadCount())) { //add new thread if necessary
		JobThread *t = new_job_thread();
		_threads.append(t);
		t->start();
	}
}

Job *JobScheduler::_get_next_job()
{
	_stats.get_next_job_count++;
	QMutexLocker l(&_mutex);
	while (1) {
		if (_jobs_to_process.isEmpty()) 
			return NULL;
		QPair<int, Job *> pair_time_job = _jobs_to_process.first();		
		if (!pair_time_job.second->is_schedulable()) { //remove this job from scheduler
			pair_time_job.second->_processing = false;
			_scheduled_job_count--;
			_jobs_to_process.pop_front();
			continue;
		}
		const int waiting_time = pair_time_job.first - sys->elapsed_time();
		if (waiting_time >= idle_time()) 
			return NULL;		
		_jobs_to_process.pop_front();		
		return pair_time_job.second;
	}
}

void JobScheduler::_insert_job(Job *job, bool busy) //call must be protected with JobScheduler::_mutex
{	
	const int next_time = sys->elapsed_time() + (busy ? 0 : job->idle_time()); //resheduled after 10 ms if not busy
	QPair<int, Job *> pair_time_job(next_time, job);
	for (QLinkedList< QPair<int, Job *> >::iterator it = _jobs_to_process.begin(); it != _jobs_to_process.end(); it++) { //insert in the "job to process" list
		if (next_time < (*it).first) { //sort by processing date
			_jobs_to_process.insert(it, pair_time_job);
			return;
		}
	}
	_jobs_to_process.append(pair_time_job);
}

void JobScheduler::_release_job(Job *job, bool busy)
{	
	_stats.release_job_count++;
	QMutexLocker l(&_mutex);
	if (!job->is_schedulable()) { //do not continue scheduling this job
		job->_processing = false;
		_scheduled_job_count--;
		return;
	}
	_insert_job(job, busy);
}

void JobScheduler::change_job_status(Job *job, int new_status)
{
	_stats.change_job_count++;
	QMutexLocker l(&job->_status_mutex);
	if (job->_status == new_status)
		return;
	job->_status = new_status;
	if (job->is_schedulable()) 
		_schedule_job(job); //schedule this job
}


void JobScheduler::get_stats(JobSchedulerStats &stats)
{
	QMutexLocker l(&_mutex);
	//copy all counters
	stats = _stats;
	_stats.clear();
	//copy special indicators
	stats.job_to_process_count = _jobs_to_process.size();
	stats.scheduled_job_count = _scheduled_job_count;
	stats.thread_count = _threads.size();
	stats.time_idled = 0;
	for (int i = 0; i < _threads.size(); i++) {
		stats.time_idled += _threads[i]->get_time_idled();
		_threads[i]->reset_time_idled();
	}		
}