//Gilles Cadet (January 2010)

#include "cymo_job.h"

using namespace CYMO;

//Job
Job::Job(int status) : 
_processing(false),
_status(status),
_status_mutex(QMutex::Recursive)
{
}

Job::~Job()
{
}

int Job::idle_time() const
{
	return 10;
}
