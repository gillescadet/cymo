//Gilles Cadet (November 2009)

#include "cymo_event_manager.h"

#include "cymo_net_peer.h"
#include "cymo_memory_manager.h"
#include "cymo_memory_pool.h"
#include "cymo_system.h"

#include <QMutexLocker>

using namespace CYMO;

//NetGameEventManager

template<>
EventManager *Singleton<EventManager>::_instance = NULL;

EventManager::EventManager() : 
_type_index(0)
{
	_ma = MemoryManager::instance()->create_memory_allocator("POOL", "NetGameEvent");
	static_cast<MemoryPool *>(_ma)->initialise(4); //16 o slot size
}

EventManager::~EventManager()
{
	for (int i = 0; i < _events.size(); i++)
		delete _events[i];
	MemoryManager::instance()->destroy_memory_allocator(_ma);
}

Event *EventManager::_create_event(EventType type, const KeyValueList &params, Time64 time, const void *pointer, const QByteArray &data)
{
	QMutexLocker l(&_mutex);
	if (time == -1)
		time = sys->current_time();
	Event *event = new (_ma) Event(type, params, time, pointer, data);
	_events.append(event);
	return event;
}

Event *EventManager::create_event(EventType type)
{
	return _create_event(type, KeyValueList(), -1, NULL, QByteArray());
}

Event *EventManager::create_event(EventType type, const KeyValueList &params)
{
	return _create_event(type, params, -1, NULL, QByteArray());
}

Event *EventManager::create_event(EventType type, const KeyValueList &params, Time64 time)
{
	return _create_event(type, params, time, NULL, QByteArray());
}

Event *EventManager::create_event(EventType type, const KeyValueList &params, Time64 time, const QByteArray &data)
{
	return _create_event(type, params, time, NULL, data);
}

Event *EventManager::create_event(EventType type, const KeyValueList &params, Time64 time, const void *pointer)
{
	return _create_event(type, params, time, pointer, QByteArray());
}

void EventManager::destroy_event(Event *event)
{
	QMutexLocker l(&_mutex);
	const int index = _events.indexOf(event);
	if (_events.indexOf(event) >= 0) {
		_events.remove(index);
		delete event;
	}
}

Event *EventManager::dequeue_event()
{
	QMutexLocker l(&_mutex);
	if (!_event_queue.isEmpty())		
		return _event_queue.dequeue();
	return NULL;
}

void EventManager::enqueue_event(Event *event)
{
	QMutexLocker l(&_mutex);
	_event_queue.enqueue(event);
}

EventType EventManager::register_type(const QString &type_name)
{
	QMutexLocker l(&_mutex);
	if (_types.contains(type_name))
		return UNDEFINED_TYPE;
	_types.insert(type_name, (EventType)_type_index);	
	return _type_index++;
}

EventType EventManager::get_type(const QString &type_name, int unknown_value)
{
	QMutexLocker l(&_mutex);
	return _types.value(type_name, (EventType)unknown_value);
}