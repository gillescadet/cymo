//Gilles Cadet (November 2009)

#ifndef CYMO_WORLD_EVENT_TYPE_H
#define CYMO_WORLD_EVENT_TYPE_H

#include "cymo_precompiler"

namespace CYMO
{
	
	//WorldEvent
	class WorldEvent
	{
	public:
		enum RegistredType
		{
			RT_UNKNOWN,
			RT_CONNECTED,
			RT_NEW_PLAYER,
			RT_DELETE_PLAYER,
			RT_CHAT,
			RT_TALK			
		};		

	public:
		WorldEvent();
		virtual ~WorldEvent();

	public:
		const QString &name() { return _name; }

	public:
		void associate_service(Service *service);
		void dispatch_event(Event *event);
		void register_type(const QString &name);

	private:
		QSttring _name;
		RegistredType type;
		QVector<Service *> _associated_services;
		
	};

}

#endif //CYMO_WORLD_EVENT_TYPE_H