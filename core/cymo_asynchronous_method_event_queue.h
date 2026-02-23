//Gilles Cadet (December 2009)

#ifndef CYMO_ASYNCRHONOUS_METHOD_EVENT_QUEUE_H
#define CYMO_ASYNCRHONOUS_METHOD_EVENT_QUEUE_H

#include "cymo_core.h"

#include "cymo_asynchronous_method.h"
#include "cymo_event.h"
#include "cymo_singleton.h"

namespace CYMO
{

	//AsynchronousMethodEventQueue
	class CYMO_CORE_API AsynchronousMethodEventQueue : public AsynchronousMethodQueue, public Singleton<AsynchronousMethodEventQueue>
	{
	public:
		const AsynchronousMethodBase *dequeue(Event *asynchronous_method_event);
		void enqueue(const AsynchronousMethodBase *asynchronous_method);

	private:
		AsynchronousMethodEventQueue();
		virtual ~AsynchronousMethodEventQueue();

	private:
		EventType _event_asynchronous_method;

		friend class Singleton<AsynchronousMethodEventQueue>;
	};

}

#endif //CYMO_ASYNCRHONOUS_METHOD_EVENT_QUEUE_H