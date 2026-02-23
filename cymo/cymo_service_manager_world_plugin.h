//Gilles Cadet (December 2009)

#ifndef CYMO_SERVICE_MANAGER_WORLD_PLUGIN_H
#define CYMO_SERVICE_MANAGER_WORLD_PLUGIN_H

#include "cymo_precompiler.h"

#include "cymo_service_manager.h"
#include "cymo_singleton.h"

namespace CYMO
{
	
	//ServiceManagerWorldPlugin
	class ServiceManagerWorldPlugin : public ServiceManagerPlugin, public Singleton<ServiceManagerWorldPlugin>
	{
	public:
		Service *create_service(const QString &name);

	private:
		ServiceManagerWorldPlugin() {}
		virtual ~ServiceManagerWorldPlugin() {}

		friend class Singleton<ServiceManagerWorldPlugin>;
	};

}

#endif //CYMO_SERVICE_MANAGER_WORLD_PLUGIN_H