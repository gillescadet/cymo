//Gilles Cadet (January 2010)

#ifndef CYMO_JOB_THREAD_H
#define CYMO_JOB_THREAD_H

#include "cymo_core.h"

#include <QThread>

namespace CYMO
{
	
	class JobScheduler;

	//JobThread
	class CYMO_CORE_API JobThread : public QThread
	{
	public:
		JobThread(JobScheduler *scheduler);
		virtual ~JobThread();

	public: //overriden fro QThread
		void run();

	public:
		void reset_time_idled() { _time_idled = 0; }
		int get_time_idled() const { return _time_idled; }		

	protected:
		virtual void clear_data() {}
		virtual void init_data() {}

	private:
		JobScheduler *_scheduler;
		volatile bool _must_stop;
		int _time_idled;
	};

}

#endif //CYMO_JOB_THREAD_H