//Gilles Cadet (December 2009)

#ifndef CYMO_CHAT_SERVICE_INTERFACE_H
#define CYMO_CHAT_SERVICE_INTERFACE_H

#include "cymo_core.h"

#include "cymo_service.h"

#include "cymo_net_group_id.h"

namespace CYMO
{

	//ChatServiceInterface		
	class CYMO_CORE_API ChatServiceInterface : public ServiceInterface
	{
	public:
		virtual bool write_to(QString message, NetGroupID group_id) = 0;
	};

}

#endif //CYMO_CHAT_SERVICE_INTERFACE_H