//Gilles Cadet (November 2009)

#ifndef CYMO_EVENT_MANAGER
#define CYMO_EVENT_MANAGER

#include "cymo_core.h"

#include "cymo_event.h"
#include "cymo_singleton.h"

#include <QByteArray>
#include <QHash>
#include <QMutex>
#include <QQueue>
#include <QString>
#include <QVector>

namespace CYMO
{

	class MemoryAllocator;

	//NetGameEventManager
	class CYMO_CORE_API EventManager : public Singleton<EventManager>
	{
	public:
		static const int UNDEFINED_TYPE = 0xFFFFFFFF;

	public:
		Event *create_event(EventType type);
		Event *create_event(EventType type, const KeyValueList &params);
		Event *create_event(EventType type, const KeyValueList &params, Time64 time);
		Event *create_event(EventType type, const KeyValueList &params, Time64 time, const QByteArray &data);
		Event *create_event(EventType type, const KeyValueList &params, Time64 time, const void *pointer);
		void destroy_event(Event *event);		
		EventType get_type(const QString &type_name, int unknown_value = -1);
		Event *dequeue_event();
		void enqueue_event(Event *event);
		EventType register_type(const QString &type_name);

	private:
		EventManager();
		virtual ~EventManager();

	private:
		Event *_create_event(EventType type, const KeyValueList &params, Time64 time, const void *pointer, const QByteArray &data);

	private:
		QMutex _mutex;
		QVector<Event *> _events;
		QQueue<Event *> _event_queue;
		QHash<QString, EventType> _types;
		int _type_index;
		MemoryAllocator *_ma;

		friend class Singleton<EventManager>;
	};

}

#endif //CYMO_EVENT_MANAGER