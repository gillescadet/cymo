//Gilles Cadet (April 2010)

#include "cymo_net_client_group.h"

#include "cymo_event_manager.h"
#include "cymo_net_handle.h"
#include "cymo_net_group_manager.h"

#include <QtDebug>

using namespace CYMO;

//NetClientGroup

NetClientGroup::NetClientGroup(const QString &name) : NetObject(name),
_event_manager(EventManager::instance()),
_group_manager(NetGroupManager::instance()),
_peer_id(NetPeer::instance()->get_peer_id())
{
	_event_type_join_group = _event_manager->register_type("join_group");
	_event_type_quit_group = _event_manager->register_type("quit_group");
	_event_type_group_update = _event_manager->register_type("group_update");
}

NetClientGroup::~NetClientGroup()
{
}

bool NetClientGroup::subscribe(int group_type)
{
	if (_group_manager->get_group(NetGroupID(group_type, _peer_id))) {
		qWarning() << "[NetClientGroup::subscribe]: peer_id  " + qNum(_peer_id) + " has already subscribed to group type " + qNum(group_type);
		return false;
	}
	return get_main_handle()->call("subscribe", group_type);
}

bool NetClientGroup::join_group(NetGroupID group_id)
{
	if (_group_manager->join_group(_peer_id, group_id, true))
		return get_main_handle()->call("join_group", group_id);
	return false;
}

bool NetClientGroup::quit_group(NetGroupID group_id)
{
	if (_group_manager->quit_group(_peer_id, group_id, true))
		return get_main_handle()->call("quit_group", group_id);
	return false;
}

int NetClientGroup::on_create_group(NetMessage *message, int peer_id, NetGroupID group_id)
{
	if (!_group_manager->create_group(peer_id, group_id)) {
		qWarning() << "[NetClientGroup::on_create_group] unable to create group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index()) + " for peer " + qNum(peer_id);
		return -1;
	}
	KeyValueList keys;	
	keys.insert("peer_id", qNum(peer_id));	
	keys.insert("group_id", qNum((int)group_id));	
	_event_manager->enqueue_event(_event_manager->create_event(_event_type_group_update, keys));
	return 0;
}

int NetClientGroup::on_join_group(NetMessage *message, int peer_id, NetGroupID group_id)
{
	if (!_group_manager->join_group(peer_id, group_id)) {
		qWarning() << "[NetClientGroup::on_join_group] unable to join peer " + qNum(peer_id) + " to group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index());
		return -1;
	}
	KeyValueList keys;
	keys.insert("peer_id", qNum(peer_id));
	keys.insert("group_id", qNum((int)group_id));	
	_event_manager->enqueue_event(_event_manager->create_event(_event_type_join_group, keys));
	return 0;
}

int NetClientGroup::on_quit_group(NetMessage *message, int peer_id, NetGroupID group_id)
{
	if (!_group_manager->quit_group(peer_id, group_id)) {
		qWarning() << "[NetClientGroup::quit_group] unable to remove peer " + qNum(peer_id) + " from group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index());
		return -1;
	}
	KeyValueList keys;
	keys.insert("peer_id", qNum(peer_id));
	keys.insert("group_id", qNum((int)group_id));	
	_event_manager->enqueue_event(_event_manager->create_event(_event_type_quit_group, keys));
	return 0;
}

int NetClientGroup::on_remove_peer(NetMessage *message, int peer_id)
{
	_group_manager->remove_peer(peer_id);
	KeyValueList keys;
	keys.insert("peer_id", qNum(peer_id));
	_event_manager->enqueue_event(_event_manager->create_event(_event_type_group_update, keys));
	return 0;
}

int NetClientGroup::on_synchronise_type(NetMessage *message, int group_type, QByteArray group_data)
{
	_group_manager->unserialise_type(group_type, group_data);
	KeyValueList keys;
	keys.insert("group_type", qNum(group_type));	
	_event_manager->enqueue_event(_event_manager->create_event(_event_type_group_update, keys));
	return 0;
}