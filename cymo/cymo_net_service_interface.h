#ifndef CYMO_NET_SERVICE_INTERFACE_H
#define CYMO_NET_SERVICE_INTERFACE_H

#include "cymo_precompiler.h"

#include "cymo_service.h"

#include "cymo_net_group_id.h"

namespace CYMO
{

	//NetServiceInterface
	class NetServiceInterface : public ServiceInterface
	{
	public:
		virtual bool connect(QString server_name, int server_port, QString login) = 0;
		virtual int get_group_type(QString type_name = "main") = 0;
		virtual NetGroupID get_active_group(QString type_name = "main") = 0;
		virtual int global_midnight_time() = 0;
		virtual bool is_connected(QString server = "master") = 0;
		virtual int player_id(QString name = "") = 0;
		virtual QString player_name(int id = -1) = 0;
	};

}

#endif //CYMO_NET_SERVICE_INTERFACE_H
