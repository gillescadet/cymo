//Gilles Cadet (January 2010)

#ifndef CYMO_JOB_SCHEDULER_H
#define CYMO_JOB_SCHEDULER_H

#include "cymo_core.h"

#include <QLinkedList>
#include <QMutex>
#include <QPair>
#include <QVector>

namespace CYMO
{

	class Job;
	class JobThread;

	//JobSchedulerStats
	struct CYMO_CORE_API JobSchedulerStats
	{
	public:
		int change_job_count;
		int get_next_job_count;
		int job_to_process_count;
		int release_job_count;
		int scheduled_job_count;
		int thread_count;
		int time_idled;
	public:
		void clear()
		{
			change_job_count = 0;
			get_next_job_count = 0;
			job_to_process_count = 0;
			release_job_count = 0;
			scheduled_job_count = 0;
			thread_count = 0;
			time_idled = 0;
		}
	};

	//JobScheduler
	class CYMO_CORE_API JobScheduler
	{
	public:		
		JobScheduler();
		virtual ~JobScheduler();

	public:
		virtual int idle_time() const;
		virtual JobThread *new_job_thread() = 0;

	public:
		void change_job_status(Job *job, int new_status);		
		void get_stats(JobSchedulerStats &stats);		

	private:
		Job *_get_next_job();		
		void _release_job(Job *job, bool busy);
		void _insert_job(Job *job, bool busy);				
		void _schedule_job(Job *job);

	private:
		QLinkedList< QPair<int, Job *> > _jobs_to_process;
		QVector<JobThread *> _threads;
		int _scheduled_job_count;
		QMutex _mutex;
		JobSchedulerStats _stats;

		friend class JobThread;
	};

}

#endif //CYMO_JOB_SCHEDULER_H