//Gilles Cadet (December 2009)

#include "cymo_asynchronous_method.h"

using namespace CYMO;

//AsynchronousMethodBase
AsynchronousMethodBase::AsynchronousMethodBase(AsynchronousMethodQueue *queue) : 
_queue(queue)
{
}

void AsynchronousMethodBase::_enqueue() const
{
	_queue->enqueue(this);			
}

void AsynchronousMethodBase::_enqueue_and_wait() const
{
	_wait_mutex.lock();
	_queue->enqueue(this);			
	_wait_condition.wait(&_wait_mutex);	
}

void AsynchronousMethodBase::_wake_up() const
{
	_wait_condition.wakeOne();
}