//Gilles Cadet (April 2010)

#ifndef CYMO_NET_CLIENT_GROUP_H
#define CYMO_NET_CLIENT_GROUP_H

#include "cymo_core.h"

#include "cymo_event.h"
#include "cymo_net_object.h"
#include "cymo_net_group_id.h"

namespace CYMO
{

	class EventManager;
	class NetGroupManager;
	class NetMessage;

	//NetClientGroup
	class CYMO_CORE_API NetClientGroup : public NetObject
	{
	public:
		NetClientGroup(const QString &name);
		virtual ~NetClientGroup();

	public:
		bool subscribe(int group_type);
		bool join_group(NetGroupID group_id);
		bool quit_group(NetGroupID group_id);
		
	public: //slots
		int on_create_group(NetMessage *message, int peer_id, NetGroupID group_id);
		int on_join_group(NetMessage *message, int peer_id, NetGroupID group_id);
		int on_quit_group(NetMessage *message, int peer_id, NetGroupID group_id);
		int on_remove_peer(NetMessage *message, int peer_id);
		int on_synchronise_type(NetMessage *message, int group_type, QByteArray group_data);

	private:
		EventManager *_event_manager;	
		EventType _event_type_join_group;
		EventType _event_type_quit_group;
		EventType _event_type_group_update;
		NetGroupManager *_group_manager;
		int _peer_id;
	};

}

#endif //CYMO_NET_CLIENT_GROUP_H