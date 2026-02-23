//Gilles Cadet (November 2009)

#include "cymo_net_client_replica.h"

#include "cymo_event_manager.h"
#include "cymo_net_handle.h"
#include "cymo_net_message.h"
#include "cymo_replica.h"
#include "cymo_system.h"

#include <QtDebug>

using namespace CYMO;

//NetClientReplica

NetClientReplica::NetClientReplica(const QString &name) : NetObject(name),
_replica(NULL)
{
}

NetClientReplica::~NetClientReplica()
{
}

void NetClientReplica::dispatch(Replica *replica)
{
	if (replica->updated()) {
		get_main_handle()->call("dispatch", replica->to_updated_data());
		replica->reset();
	}
}

void NetClientReplica::synchronize(Replica *replica)
{
	_replica = replica;
}

int NetClientReplica::_on_update(NetMessage *message, QByteArray property_data)
{
	if (!_replica) {
		qWarning() << "[NetClientReplica::_on_update] no associated replica";
		return -1;
	}
	_replica->from_updated_data(property_data);
	_replica->synchronize(message->send_time - sys->start_time());
	_replica->reset();
	return 0;
}
