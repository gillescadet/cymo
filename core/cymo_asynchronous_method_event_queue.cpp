//Gilles Cadet (December 2009)

#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_event_manager.h"

#include <QByteArray>
#include <QDataStream>
#include <QVariant>

using namespace CYMO;

//AsynchronousMethodEventQueue

template<>
AsynchronousMethodEventQueue *Singleton<AsynchronousMethodEventQueue>::_instance = NULL;

AsynchronousMethodEventQueue::AsynchronousMethodEventQueue()
{
	_event_asynchronous_method = EventManager::instance()->register_type("asynchronous_method");
}

AsynchronousMethodEventQueue::~AsynchronousMethodEventQueue()
{
}

void AsynchronousMethodEventQueue::enqueue(const AsynchronousMethodBase *asynchronous_method)
{
	Event *event = EventManager::instance()->create_event(_event_asynchronous_method, KeyValueList(), 0, reinterpret_cast<const void *>(asynchronous_method));
	EventManager::instance()->enqueue_event(event);
}

const AsynchronousMethodBase *AsynchronousMethodEventQueue::dequeue(Event *asynchronous_method_event)
{
	return reinterpret_cast<const AsynchronousMethodBase *>(asynchronous_method_event->pointer());
}