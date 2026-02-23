//Gilles Cadet (April 2010)

#include "cymo_net_group_manager.h"

#include "cymo_net_group.h"

using namespace CYMO;

#include <QBuffer>
#include <QDataStream>
#include <QtDebug>

//#define DEBUG_CYMO_NET_MANAGER

template<>
NetGroupManager *Singleton<NetGroupManager>::_instance = NULL;

//NetGroupManager

NetGroupManager::NetGroupManager() :
_group_index(0)
{
}

NetGroupManager::~NetGroupManager()
{
	for (QHash<NetGroupID, NetGroup *>::iterator it = _groups.begin(); it != _groups.end(); ++it) {
		break_group(it.key());
		delete it.value();
	}
	for (QHash<int , PeerGroupMap *>::iterator it = _types.begin(); it != _types.end(); ++it)
		delete it.value();
}

NetGroup *NetGroupManager::create_group(int peer_id, NetGroupID group_id)
{		
	//create type if necessary
	PeerGroupMap *peer_group_map = _types.value(group_id.type(), NULL);
	if (!peer_group_map) {
		peer_group_map = new PeerGroupMap;
		_types.insert(group_id.type(), peer_group_map);
	}	
	if (peer_group_map->contains(peer_id)) {
		qWarning() << "[NetGroupManager::create_group] a group " + qNum(group_id.type()) + " is already created for peer " + qNum(peer_id);
		return NULL;
	}	
	//create the group
	NetGroup *group = new NetGroup(group_id, peer_id);
	_groups.insert(group_id, group);
	peer_group_map->insert(group->owner(), group);	
	return group;
}

NetGroup *NetGroupManager::get_group(NetGroupID group_id)
{
	return _groups.value(group_id, NULL);
}

NetGroup *NetGroupManager::get_owned_group(int type, int peer_id)
{
	PeerGroupMap *peer_group_map = _types.value(type, NULL);
	if (peer_group_map)
		return peer_group_map->value(peer_id, NULL);
	return NULL;
}

NetGroup *NetGroupManager::get_attached_group(int type, int peer_id)
{
	PeerGroupMap *peer_group_map = _types.value(type, NULL);
	if (peer_group_map) {		
		for (PeerGroupMap::iterator it = peer_group_map->begin(); it != peer_group_map->end(); ++it) {
			NetGroup *group = it.value();
			if (group->is_peer_attached(peer_id))
				return group;
		}
	}
	return NULL;
}

QVector<NetGroupID> NetGroupManager::get_active_groups(int type) const
{
	QVector<NetGroupID> group_ids;
	PeerGroupMap *peer_group_map = _types.value(type, NULL);
	if (peer_group_map) {
		group_ids.reserve(peer_group_map->size());
		for (PeerGroupMap::iterator it = peer_group_map->begin(); it != peer_group_map->end(); ++it) {
			NetGroup *group = it.value();
			if (!group->is_empty())
				group_ids.append(group->group_id());
		}
	}
	return group_ids;
}

QVector<int> NetGroupManager::get_active_types() const
{
	QVector<int> group_types;
	for (QHash<int, PeerGroupMap *>::const_iterator it = _types.begin(); it != _types.end(); ++it) {
		const PeerGroupMap *peer_group_map = it.value();
		if (peer_group_map && !peer_group_map->isEmpty())
			group_types.append(it.key());
	}
	return group_types;
}

void NetGroupManager::destroy_group(NetGroupID group_id)
{
	NetGroup *group = get_group(group_id);
	if (!group)
		return;
	int peer_id = group->owner();
#ifdef DEBUG_CYMO_NET_MANAGER
	qDebug() << "[NetGroupManager::destroy_group] owner " + qNum(peer_id);
#endif
	if (group->size() > 1) { //not alone: quit the group
#ifdef DEBUG_CYMO_NET_MANAGER
		qDebug() << "[NetGroupManager::destroy_group] before quit group";
		group->print();
#endif
		quit_group(peer_id, group_id);
#ifdef DEBUG_CYMO_NET_MANAGER
		qDebug() << "[NetGroupManager::destroy_group] after quit group";
		group->print();
#endif
		group = get_owned_group(group_id.type(), peer_id);
#ifdef DEBUG_CYMO_NET_MANAGER
		qDebug() << "[NetGroupManager::destroy_group] new group";
		group->print();
#endif
		group_id = group->group_id();
	}
	if (group->is_empty()) { //in another group: come back
		NetGroup *attached_group = get_attached_group(group_id.type(), peer_id);
		attached_group->_detach_peer(peer_id);
		group->_attach_peer(peer_id);
	}
	Q_ASSERT_X(group->is_alone(peer_id), "NetGroupManager::destroy_group", "peer is not alone");
	_groups.remove(group_id);
	PeerGroupMap *peer_group_map = _types.value(group_id.type(), NULL);
	if (peer_group_map) {
		peer_group_map->remove(peer_id);
		if (peer_group_map->isEmpty()) {
			delete peer_group_map;
			_types.remove(group_id.type());
		}
	}
	delete group;
}

void NetGroupManager::destroy_type(int type)
{
	PeerGroupMap *peer_group_map = _types.value(type, NULL);
	if (peer_group_map) {
		_types.remove(type); //remove firstly this else destroy_group will alter the vector
		for (PeerGroupMap::iterator it = peer_group_map->begin(); it != peer_group_map->end(); ++it)
			destroy_group(it.value()->group_id());
		delete peer_group_map;
	}
}

bool NetGroupManager::join_group(int peer_id, NetGroupID group_id, bool check_only)
{
	NetGroup *src_group = get_owned_group(group_id.type(), peer_id);
	//check existing source group	
	if (!src_group) {
		qWarning() << "[NetGroupManager::join_group] source group type " + qNum(group_id.type()) + " for peer id " + qNum(peer_id) + " does not exist";
		return false;
	}
	//check existing destination group
	NetGroup *dst_group = get_group(group_id);
	if (!dst_group) {
		qWarning() << "[NetGroupManager::join_group] destination group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index()) + " does not exist";
		return false;
	}	
	//check different group	
	if (src_group == dst_group) {
		qWarning() << "[NetGroupManager::join_group] equal group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index());
		return false;
	}	
	//check alone src group
	if (!src_group->is_alone(peer_id)) {
		qWarning() << "[NetGroupManager::join_group] can not join a group if not alone in group type " + qNum(group_id.type()) + " for peer " + qNum(peer_id);
		return false;
	}	
	//check not empty dst group
	if (dst_group->is_empty()) {
		qWarning() << "[NetGroupManager::join_group] can not join an empty group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index());
		return false;
	}
	if (!check_only) {
		//join the group
		src_group->_clear();
		dst_group->_attach_peer(peer_id);
	}
	return true;
}

bool NetGroupManager::quit_group(int peer_id, NetGroupID group_id, bool check_only)
{
	NetGroup *src_group = get_owned_group(group_id.type(), peer_id);
	//check existing source group	
	if (!src_group) {
		qWarning() << "[NetGroupManager::join_group] source group type " + qNum(group_id.type()) + " for peer id " + qNum(peer_id) + " does not exist";
		return false;
	}
	//check existing destination group
	NetGroup *dst_group = get_group(group_id);
	if (!dst_group) {
		qWarning() << "[NetGroupManager::join_group] destination group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index()) + " does not exist";
		return false;
	}		
	//check attached to dst group
	if (!dst_group->is_peer_attached(peer_id)) {
		qWarning() << "[NetGroupManager::quit_group] peer " + qNum(peer_id) + " is not attached to group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index());
		return false;
	}
	//check alone dst group
	if (dst_group->is_alone(peer_id)) {
		qWarning() << "[NetGroupManager::join_group] alone in destination group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index());
		return false;
	}
	if (!check_only) {//quit the group
		dst_group->_detach_peer(peer_id);
		if (src_group == dst_group) {//find an empty group and swap owners
			int swap_peer_id = -1;
			NetGroup::Iterator it = dst_group->get_peer_iterator();
			while (it.has_next()) { //find the highest peer id in order to be consistent on server and client side
				int dst_peer_id = dst_group->get_next_peer(it);
				if (dst_peer_id != peer_id)
					swap_peer_id = __max(swap_peer_id, dst_peer_id);
			}			
			Q_ASSERT_X(swap_peer_id >= 0, "NetGroupManager::quit_group", "bad swap peer id");					
			NetGroup *swap_group = get_owned_group(group_id.type(), swap_peer_id);
			Q_ASSERT_X(swap_group->is_empty(), "NetGroupManager::quit_group", "not empty group");								
			PeerGroupMap *peer_group_map = _types.value(group_id.type());			
			peer_group_map->insert(swap_peer_id, src_group);
			src_group->_change_owner(swap_peer_id);
			//use another group
			peer_group_map->insert(peer_id,  swap_group);
			swap_group->_change_owner(peer_id);			
			swap_group->_attach_peer(peer_id);			
		}
		else			
			//return to own group
			src_group->_attach_peer(peer_id);
	}
	return true;
}

bool NetGroupManager::break_group(NetGroupID group_id)
{
	//check existing destination group
	NetGroup *dst_group = get_group(group_id);
	if (!dst_group) {
		qWarning() << "[NetGroupManager::break_group] destination group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index()) + " does not exist";
		return false;
	}	
	//detach all
	bool quit_result = true;
	NetGroup::Iterator it = dst_group->get_peer_iterator();
	while (it.has_next()) {
		const int peer_id = dst_group->get_next_peer(it);
		if (peer_id != dst_group->owner()) {
			NetGroup *src_group = get_owned_group(group_id.type(), peer_id);
			Q_ASSERT_X(src_group, "NetGroupManager::break_group",  "not existing group");
			Q_ASSERT_X(src_group->is_empty(), "NetGroupManager::break_group",  "not empty group");
			//return to its own group
			src_group->_attach_peer(peer_id);	
		}
	}
	dst_group->_clear();
	return true;
}

void NetGroupManager::remove_peer(int peer_id)
{
	QList<int> types = _types.keys();
	for (int i = 0; i < types.size(); i++) {
		NetGroup *group = get_owned_group(types[i], peer_id);
		if (group)
			destroy_group(group->group_id());
	}
}

void NetGroupManager::unserialise_type(int type, QByteArray &ba)
{
	//clear all groups for this type
	destroy_type(type);	
	QBuffer buf_in(&ba);
	QDataStream ds(&buf_in);
	buf_in.open(QIODevice::ReadOnly);	
	unsigned short group_count;
	ds >> group_count;
	if (!group_count)
		return;
	PeerGroupMap *peer_group_map = new PeerGroupMap;
	_types.insert(type, peer_group_map);
	for (int i = 0; i < group_count; i++) { //create all groups
		NetGroup *group = new NetGroup;
		group->_unserialise(ds);
		_groups.insert(group->group_id(), group);		
		peer_group_map->insert(group->owner(), group);
	}
}

QByteArray NetGroupManager::serialise_type(int type)
{
	QByteArray ba;
	QBuffer buf_out(&ba);
	QDataStream ds(&buf_out);
	buf_out.open(QIODevice::WriteOnly);
	PeerGroupMap *peer_group_map = _types.value(type, NULL);
	if (!peer_group_map)
		ds << (unsigned short)0;
	else {
		ds << (unsigned short)peer_group_map->size();
		for (PeerGroupMap::iterator it = peer_group_map->begin(); it != peer_group_map->end(); ++it)
			it.value()->_serialise(ds);
	}
	return ba;
}