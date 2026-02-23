//Gilles Cadet (December 2009)

#ifndef CYMO_CHAT_SERVICE_INTERFACE_OBJECT_H
#define CYMO_CHAT_SERVICE_INTERFACE_OBJECT_H

#include "cymo_core.h"

#include "cymo_service.h"
#include "cymo_chat_service.h"

namespace CYMO
{

	//ChatServiceInterfaceObject
	class ChatServiceInterfaceObject : public ServiceInterfaceObject, public ChatServiceInterface
	{
		Q_OBJECT

	public:
		ChatServiceInterfaceObject(ChatService *service) : _service(service)
		{
			CYMO_SERVICE_CONNECT_METHOD(write_to(const QString &, int));
		}

	public:
		bool write_to(const QString &message, int peer_id)
		{
			lock_return_value();
			emit _write_to(message, peer_id);
			return get_return_value<bool>();
		}

	signals:
		bool _write_to(const QString &message, int peer_id);

	private:
		ChatService *_service;
	};

}

#endif //CYMO_CHAT_SERVICE_INTERFACE_OBJECT_H