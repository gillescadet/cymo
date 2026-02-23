//Gilles Cadet (November 2009)

#ifndef CYMO_NET_CLIENT_REPLICA_H
#define CYMO_NET_CLIENT_REPLICA_H

#include "cymo_core.h"

#include "cymo_net_object.h"

namespace CYMO
{

	class NetMessage;
	class Replica;

	//NetClientReplica
	class CYMO_CORE_API NetClientReplica : public NetObject
	{
	public:
		NetClientReplica(const QString &name);
		virtual ~NetClientReplica();

	public:
		void dispatch(Replica *replica);
		void synchronize(Replica *replica);

	public: //slots
		int _on_update(NetMessage *message, QByteArray  property_data);

	private:
		Replica *_replica;
	};

}

#endif //CYMO_NET_CLIENT_REPLICA_H