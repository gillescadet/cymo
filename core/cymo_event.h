//Gilles Cadet (November 2009)

#ifndef CYMO_EVENT_H
#define CYMO_EVENT_H

#include "cymo_core.h"

#include "cymo_key_value_list.h"
#include "cymo_memory_allocator_object.h"
#include "cymo_time64.h"

#include <QString>

namespace CYMO
{

	//EventType
	typedef int EventType;

	//NetGameEvent
	class CYMO_CORE_API Event : public MemoryAllocatorObject<Event>
	{
	public:
		Time64 time() const { return _time; }
		EventType type() const { return _type; }
		const KeyValueList &params() const { return _params; }
		const QByteArray &data() const { return _data; }
		const void *pointer() const { return _pointer; }

	private:
		Event(EventType type, const KeyValueList &params, Time64 time, const void *pointer, const QByteArray &data) : 
		   _type(type), _params(params), _time(time), _pointer(pointer), _data(data) {}
		~Event() {}

	private:
		const EventType _type;		
		const KeyValueList _params;
		const Time64 _time;
		const void *_pointer;
		const QByteArray _data;		

		friend class EventManager;
	};
}

#endif //CYMO_EVENT_H