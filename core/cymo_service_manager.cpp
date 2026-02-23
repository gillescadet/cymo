//Gilles Cadet (November 2009)

#include "cymo_service_manager.h"

#include "cymo_chat_service.h"
#include "cymo_group_service.h"
#include "cymo_replica_service.h"
#include "cymo_voice_service.h"

#include <QString>

using namespace CYMO;

//ServiceManager

template<>
ServiceManager *Singleton<ServiceManager>::_instance = NULL;

ServiceManager::ServiceManager()
{
}

ServiceManager::~ServiceManager()
{
	for (int i = 0; i < _services.size(); i++)
		delete _services[i];
	for (int i = 0; i < _plugins.size(); i++)
		delete _plugins[i];
}

void ServiceManager::register_plugin(ServiceManagerPlugin *plugin)
{
	_plugins.append(plugin);
}

Service *ServiceManager::create_service(const QString &name)
{
	if (name == "CHAT") {
		ChatService *chat_service = new ChatService(name);
		_services.append(chat_service);
		return chat_service;
	}
	else if (name == "GROUP") {
		GroupService *group_service = new GroupService(name);
		_services.append(group_service);
		return group_service;
	}
	else if (name == "REPLICA") {
		ReplicaService *replica_service = new ReplicaService(name);
		_services.append(replica_service);
		return replica_service;
	}
	else if (name == "VOICE") {
		VoiceService *voice_service = new VoiceService(name);
		_services.append(voice_service);
		return voice_service;
	}
	else {
		for (int i = 0; i < _plugins.size(); i++) {
			Service *plugin_service = _plugins[i]->create_service(name);
			if (plugin_service) {
				_services.append(plugin_service);
				return plugin_service;
			}
		}
	}
	return NULL;
}

void ServiceManager::destroy_service(Service *service)
{
	const int index = _services.indexOf(service);
	if (index >= 0) {
		_services.remove(index);
		delete service;
	}
}