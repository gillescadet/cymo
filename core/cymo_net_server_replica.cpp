#include "cymo_net_server_replica.h"

#include "cymo_net_handle.h"
#include "cymo_net_message.h"

using namespace CYMO;

NetServerReplica::NetServerReplica(const QString &name) : NetObject(name)
{
}

NetServerReplica::~NetServerReplica()
{
}

int NetServerReplica::dispatch(NetMessage *message, QByteArray property_data)
{
	_last_send_time = message->send_time;
	_last_property_data = property_data;
	for (int i = 0; i < _handles.size(); i++) {
		if (_handles[i]->handle_id() != message->sender->handle_id()) {
			_handles[i]->set_next_call_time(message->send_time);
			_handles[i]->call("_on_update", property_data);
		}
	}
	return 0;
}

void NetServerReplica::on_attach(NetHandle *nh)
{
	if (!_last_property_data.isEmpty()) { //synhronisation
		nh->set_next_call_time(_last_send_time);
		nh->call("_on_update", _last_property_data);
	}
	_handles.append(nh);
}

void NetServerReplica::on_detach(NetHandle *nh)
{
	const int index = _handles.indexOf(nh);
	if (index >= 0)
		_handles.remove(index);
}
