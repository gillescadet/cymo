//Gilles Cadet (November 2009)

#include "cymo_world_event.h"

#include "cymo_event_manager.h"
#include "cymo_service.h"

#include <QStringList>
#include <QtDebug>

using namespace CYMO;

//WorldEvent

WorldEvent::WorldEvent(const QString &name, EventType event_type, WorldRegistredType registred_type) :
_name(name),
_event_type(event_type),
_registred_type(registred_type)
{
}

WorldEvent::~WorldEvent()
{
}

void WorldEvent::associate_service(Service *service)
{
	_associated_services.insert(service);
}

void WorldEvent::dispatch_event(Event *event)
{
	for (QSet<Service *>::iterator it = _associated_services.begin(); it != _associated_services.end(); ++it)
		if ((*it)->is_started())
			(*it)->event(event);
}

//WorldEventManager

WorldEventManager::WorldEventManager()
{
}

WorldEventManager::~WorldEventManager()
{
	for (int i = 0; i < _events.size(); i++)
		if (_events[i])
			delete _events[i];
}

void WorldEventManager::register_service(Service *service)	
{
	QStringList accepted_events = service->accepted_events();
	if (accepted_events.isEmpty())
		return;
	for (int i = 0; i < _events.size(); i++) {
		if (_events[i]) {
			for (int j = 0; j < accepted_events.size(); j++)
				if (_events[i]->name() == accepted_events[j]) {
					_events[i]->associate_service(service);
					accepted_events.removeAt(j);
					if (accepted_events.isEmpty())
						return;
					break;
				}
		}
	}
	//Q_ASSERT_X(accepted_events.isEmpty(), "WorldEventManager::register_service", "Events not found");
}

WorldEvent *WorldEventManager::get_event(EventType event_type)
{
	const int index = (int)event_type;
	if (index >= 0 && index < _events.size())
		return _events[index];
	return NULL;
}

void WorldEventManager::register_event(const QString &name, WorldRegistredType registred_type)
{
	EventType event_type = EventManager::instance()->get_type(name);
	Q_ASSERT_X(event_type >= 0, "WorldEventManager::register_event", "Unknown event");
	if (_events.size() < event_type + 1)
		_events.resize(event_type + 1);
	if (_events[event_type]) {
		qWarning() << "[WorldEventManager::register_event] event " + name + " is alaready regsitred";
		return;
	}
	_events[event_type] = new WorldEvent(name, event_type, registred_type);
}