//Gilles Cadet (November 2009)

#ifndef CYMO_WORLD_EVENT_H
#define CYMO_WORLD_EVENT_H

#include "cymo_precompiler.h"

#include "cymo_event.h"

#include <QSet>
#include <QVector>

namespace CYMO
{

	class Service;

	//WorldRegistredType
	enum WorldRegistredType
	{
		WRT_ASYNCHRONOUS_METHOD,
		WRT_CHANGE_CAMERA_LOGIC,
		WRT_CHAT,
		WRT_CONNECTED,
		WRT_DELETE_PLAYER,
		WRT_GROUP_UPDATE,
		WRT_HIDE_WIDGET,
		WRT_JOIN_GROUP,
		WRT_MAIN_GROUP_ADD,
		WRT_MAIN_GROUP_DEL,
		WRT_MAIN_GROUP_OPEN,
		WRT_MAIN_GROUP_CLOSE,		
		WRT_MESSAGE,
		WRT_NEW_PLAYER,				
		WRT_QUIT_GROUP,		
		WRT_TALK,
		WRT_UPDATE_SCREENS_SIZE
	};
	
	//WorldEvent
	class WorldEvent
	{
	public:
		WorldEvent(const QString &name, EventType event_type, WorldRegistredType registred_type);
		virtual ~WorldEvent();

	public:
		EventType event_type() const { return _event_type; }
		const QString &name() const { return _name; }
		WorldRegistredType registred_type() const { return _registred_type; }

	public:
		void associate_service(Service *service);
		void dispatch_event(Event *event);		

	private:
		const QString _name;
		const EventType _event_type;
		const WorldRegistredType _registred_type;
		QSet<Service *> _associated_services;
		
	};

	//WorldEventManager
	class WorldEventManager
	{
	public:
		WorldEventManager();
		virtual ~WorldEventManager();

	public:		
		WorldEvent *get_event(EventType event_type);
		void register_event(const QString &name, WorldRegistredType registred_type);
		void register_service(Service *service);

	private:
		QVector<WorldEvent *> _events;
	};

}

#endif //CYMO_WORLD_EVENT_H