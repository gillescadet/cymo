//Gilles Cadet (April 2010)

#ifndef CYMO_NET_GROUP_MANAGER_H
#define CYMO_NET_GROUP_MANAGER_H

#include "cymo_core.h"

#include "cymo_singleton.h"

#include "cymo_net_group_id.h"

#include <QHash>
#include <QSet>
#include <QVector>

namespace CYMO
{

	class NetGroup;
	
	//NetGroupManager
	class NetGroupManager : public Singleton<NetGroupManager>
	{
	public:
		typedef QHash<int, NetGroup *> PeerGroupMap;
	public:
		NetGroup *create_group(int peer_id, NetGroupID group_id);
		NetGroup *get_group(NetGroupID group_id);
		NetGroup *get_attached_group(int type, int peer_id);
		NetGroup *get_owned_group(int type, int peer_id);
		QVector<NetGroupID> get_active_groups(int type) const;
		QVector<int> get_active_types() const;
		bool break_group(NetGroupID group_id);
		void destroy_group(NetGroupID group_id);
		void destroy_type(int type);
		bool join_group(int peer_id, NetGroupID group_id, bool check_only = false);
		bool quit_group(int peer_id, NetGroupID group_id, bool check_only = false);		
		void remove_peer(int peer_id);

	public:
		void unserialise_type(int type, QByteArray &ba);
		QByteArray serialise_type(int type);

	private:
		NetGroupManager();
		virtual ~NetGroupManager();

	private:
		QHash<int, PeerGroupMap *> _types;
		QHash<NetGroupID, NetGroup *> _groups;
		int _group_index;

		friend class Singleton<NetGroupManager>;
	};

}

#endif //CYMO_NET_GROUP_MANAGER_H