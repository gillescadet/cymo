//Gilles Cadet (November 2009)

#ifndef CYMO_NET_SERVER_REPLICA_H
#define CYMO_NET_SERVER_REPLICA_H

#include "cymo_core.h"

#include "cymo_net_object.h"
#include "cymo_time64.h"

#include <QVector>

namespace CYMO
{

	class NetMessage;

	//NetServerReplica
	class CYMO_CORE_API NetServerReplica : public NetObject
	{
	public:
		NetServerReplica(const QString &name);
		virtual ~NetServerReplica();

	public: //slots
		int dispatch(NetMessage *message, QByteArray property_data);

	protected: //overriden from NetObject
		void on_attach(NetHandle *nh);
		void on_detach(NetHandle *nh);

	private:
		QVector<NetHandle *> _handles;
		Time64 _last_send_time;
		QByteArray _last_property_data;
	};

}

#endif //CYMO_NET_SERVER_REPLICA_H