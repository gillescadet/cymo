//Gilles Cadet (April 2010)

#include "cymo_net_group.h"

#include <QtDebug>

using namespace CYMO;

//NetGroup

NetGroup::NetGroup(NetGroupID group_id, int peer_id) : 
_group_id(group_id),
_owner_peer_id(peer_id)
{
	_attach_peer(peer_id);
}

NetGroup::~NetGroup()
{
}

void NetGroup::_attach_peer(int peer_id)
{
	_attached_peer_ids.insert(peer_id);
}

void NetGroup::_clear()
{
	_attached_peer_ids.clear();
}

void NetGroup::_detach_peer(int peer_id)
{
	_attached_peer_ids.remove(peer_id);
}

bool NetGroup::is_peer_attached(int peer_id) const
{
	return _attached_peer_ids.contains(peer_id);
}

NetGroup::Iterator NetGroup::get_peer_iterator() const
{
	Iterator it;
	it.init(_attached_peer_ids.begin(), _attached_peer_ids.end());
	return it;
}

int NetGroup::get_next_peer(Iterator &it) const
{
	if (it.has_next())
		return it.next<int>();
	return -1;
}

void NetGroup::_serialise(QDataStream& stream)
{
	stream << _group_id;
	stream << _owner_peer_id;
	stream << _attached_peer_ids;
}

void NetGroup::_unserialise(QDataStream& stream)
{
	stream >> _group_id;
	stream >> _owner_peer_id;
	stream >> _attached_peer_ids;
}

void NetGroup::print() const
{
	qDebug() << "Group owner " + qNum(_owner_peer_id) + ", type " + qNum(_group_id.type()) + ", index " + qNum(_group_id.index());
	for (QSet<int>::const_iterator it = _attached_peer_ids.begin(); it != _attached_peer_ids.end(); ++it)
		qDebug() << " - peer " + qNum(*it);				
}