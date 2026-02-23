//Gilles Cadet (April 2010)

#ifndef CYMO_NET_SERVER_GROUP_H
#define CYMO_NET_SERVER_GROUP_H

#include "cymo_core.h"

#include "cymo_net_object.h"

#include "cymo_net_group_id.h"

#include <QHash>
#include <QSet>
#include <QVector>

namespace CYMO
{

	class NetGroupManager;
	class NetMessage;

	//NetServerGroup
	class CYMO_CORE_API NetServerGroup : public NetObject
	{
	public:
		NetServerGroup(const QString &name);
		virtual ~NetServerGroup();

	public: //slots
		int subscribe(NetMessage *message, int group_type);
		int join_group(NetMessage *message, NetGroupID group_id);
		int quit_group(NetMessage *message, NetGroupID group_id);

	protected: //overriden from NetObject
		void on_attach(NetHandle *nh);
		void on_detach(NetHandle *nh);

	private:
		int _quit_group(int peer_id, NetGroupID group_id);

	private:
		NetGroupManager *_group_manager;
		QHash<int, QVector<NetHandle *> *> _type_subscribers;
		QSet<NetHandle *> _all_subscribers;
		int _group_index;
	};

}

#endif //CYMO_NET_SERVER_GROUP_H