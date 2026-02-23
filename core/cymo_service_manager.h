//Gilles Cadet (November 2009)

#ifndef CYMO_SERVICE_MANAGER_H
#define CYMO_SERVICE_MANAGER_H

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QVector>

namespace CYMO
{
	class Service;

	//ServiceManagerPlugin
	class CYMO_CORE_API ServiceManagerPlugin
	{
	public:
		virtual Service *create_service(const QString &name) = 0;
	};

	//ServiceManager
	class CYMO_CORE_API ServiceManager : public Singleton<ServiceManager>
	{
	public:		
		Service *create_service(const QString &name);
		void destroy_service(Service *service);		
		void register_plugin(ServiceManagerPlugin *plugin);

	private:
		ServiceManager();
		virtual ~ServiceManager();
	
	private:
		QVector<Service *> _services;
		QVector<ServiceManagerPlugin *> _plugins;

		friend class Singleton<ServiceManager>;
	};

}

#endif //CYMO_SERVICE_MANAGER_H