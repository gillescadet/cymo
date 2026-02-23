//Gilles Cadet (April 2010)

#include "cymo_net_server_group.h"

#include "cymo_net_group.h"
#include "cymo_net_group_manager.h"
#include "cymo_net_handle.h"
#include "cymo_net_message.h"

#include <QtDebug>

using namespace CYMO;

//NetServerGroup

NetServerGroup::NetServerGroup(const QString &name) : NetObject(name),
_group_manager(NetGroupManager::instance()),
_group_index(0)
{
}

NetServerGroup::~NetServerGroup()
{
}

int NetServerGroup::subscribe(NetMessage *message, int group_type)
{
	const int peer_id = message->sender->handle_id().peer_id();
	QVector<NetHandle *> *handles = _type_subscribers.value(group_type, NULL);	
	if (handles && handles->indexOf(message->sender) >= 0) {
		qWarning() << "[NetServerGroup::subscribe]: peer_id  " + qNum(peer_id) + " has already subscribed to group type " + qNum(group_type);
		return -1;
	}
	//create group
	NetGroup *group = _group_manager->create_group(peer_id, NetGroupID(group_type, _group_index++));
	if (!group) {
		qWarning() << "[NetServerGroup::subscribe]: unable to create group for " + qNum(peer_id);
		return -1;
	}
	//add handle
	if (!handles) {
		handles = new QVector<NetHandle *>;
		_type_subscribers.insert(group_type, handles);
	}
	handles->append(message->sender);
	//synchronise all peers (excepted current) of this group type
	for (int i = 0; i < handles->size(); i++) {
		NetHandle *handle = handles->at(i);
		if (handle != message->sender)
			handle->call("on_create_group", peer_id, group->group_id());
	}
	//synchronise current handle with all groups of this type
	QByteArray group_data = _group_manager->serialise_type(group_type);
	message->sender->call("on_synchronise_type", group_type, group_data);
	return 0;
}

int NetServerGroup::join_group(NetMessage *message, NetGroupID group_id)
{
	const int peer_id = message->sender->handle_id().peer_id();
	if (!_group_manager->join_group(peer_id, group_id)) {
		qWarning() << "[NetServerGroup::subscribe]: unable to join group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index()) + " for " + qNum(peer_id);
		return -1;
	}
	QVector<NetHandle *> *handles = _type_subscribers.value(group_id.type(), NULL);	
	if (handles) { //synchronise all peers of this group type
		for (int i = 0; i < handles->size(); i++)
			handles->at(i)->call("on_join_group", peer_id, group_id);
	}
	return 0;
}

int NetServerGroup::quit_group(NetMessage *message, NetGroupID group_id)
{
	const int peer_id = message->sender->handle_id().peer_id();
	return _quit_group(peer_id, group_id);
}

int NetServerGroup::_quit_group(int peer_id, NetGroupID group_id)
{	
	if (!_group_manager->quit_group(peer_id, group_id)) {
		qWarning() << "[NetServerGroup::subscribe]: unable to quit group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index()) + " for " + qNum(peer_id);
		return -1;
	}
	QVector<NetHandle *> *handles = _type_subscribers.value(group_id.type(), NULL);	
	if (handles) { //synchronise all peers of this group type
		for (int i = 0; i < handles->size(); i++)
			handles->at(i)->call("on_quit_group", peer_id, group_id);
	}
	return 0;
}

void NetServerGroup::on_attach(NetHandle *nh)
{
	_all_subscribers.insert(nh);
}

void NetServerGroup::on_detach(NetHandle *nh)
{
	const int peer_id = nh->handle_id().peer_id();
	//first: quit all groups and send appropriate events
	QVector<int> types = _group_manager->get_active_types();
	for (int i = 0; i < types.size(); i++) {
		NetGroup *group = _group_manager->get_owned_group(types[i], peer_id);
		if (group)
			_quit_group(peer_id, group->group_id());
	}
	//next: remove peer
	_group_manager->remove_peer(peer_id);
	for (QSet<NetHandle *>::iterator it = _all_subscribers.begin(); it != _all_subscribers.end(); ++it) {
		NetHandle *handle = *it;
		if (handle != nh)
			handle->call("on_remove_peer", peer_id);
	}
	_all_subscribers.remove(nh);
	QList<int> group_types = _type_subscribers.keys();
	for (int i = 0; i < group_types.size(); i++) {
		const int group_type = group_types[i];
		QVector<NetHandle *> *handles = _type_subscribers.value(group_type, NULL);			
		if (handles) {
			const int index = handles->indexOf(nh);
			if (index >= 0) {
				handles->remove(index);
				if (handles->isEmpty()) {
					delete handles;
					_type_subscribers.remove(group_type);
				}
			}
		}
	}
}