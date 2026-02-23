//Gilles Cadet (December 2009)

#ifndef CYMO_GROUP_SERVICE_INTERFACE_H
#define CYMO_GROUP_SERVICE_INTERFACE_H

#include "cymo_core.h"

#include "cymo_net_group_id.h"
#include "cymo_service.h"

namespace CYMO
{

	class NetGroup;

	//GroupServiceInterface		
	class CYMO_CORE_API GroupServiceInterface : public ServiceInterface
	{
	public:
		virtual QVector<NetGroupID> get_active_groups(int group_type) = 0;
		virtual QVector<int> get_active_types() = 0;
		virtual NetGroup *get_attached_group(int type, int peer_id) = 0;
		virtual NetGroup *get_group(NetGroupID group_id) = 0;
		virtual bool join_group(NetGroupID group_id) = 0;
		virtual bool quit_group(NetGroupID group_id) = 0;
		virtual bool subscribe(int group_type) = 0;	
	};

}

#endif //CYMO_GROUP_SERVICE_INTERFACE_H