//Gilles Cadet (November 2009)

#ifndef CYMO_SERVICE_H
#define CYMO_SERVICE_H

#include "cymo_core.h"

#include "cymo_key_value_list.h"

namespace CYMO
{

	class Event;

	//ServiceInterface
	class CYMO_CORE_API ServiceInterface
	{
	protected:
		ServiceInterface();
		virtual ~ServiceInterface();
	};

	//Service
	class CYMO_CORE_API Service
	{
	public:
		const QString &name() const { return _name; }		

	public:		
		virtual QStringList accepted_events() = 0;
		virtual void event(Event *game_event) = 0;
		virtual void get_statistics(KeyValueList &stats) = 0;
		virtual bool initialise(const KeyValueList &params = KeyValueList()) = 0;		
		virtual bool is_started() const = 0;		
		virtual void pre_update(float elapsed_time) {};				
		virtual ServiceInterface *service_interface() = 0;		
		virtual void start() = 0;
		virtual void stop() = 0;				
		virtual void update(float elapsed_time) = 0;				

	protected:
		Service(const QString &name);
		virtual ~Service();

	private:
		const QString _name;

		friend class ServiceManager;
	};
}

#endif //CYMO_SERVICE_H