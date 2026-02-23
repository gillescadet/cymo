//Gilles Cadet (April 2010)

#ifndef CYMO_NET_GROUP_H
#define CYMO_NET_GROUP_H

#include "cymo_core.h"

#include "cymo_iterator.h"
#include "cymo_net_group_id.h"

#include <QByteArray>
#include <QSet>

namespace CYMO
{

	//NetGroup
	class CYMO_CORE_API NetGroup
	{
	public:
		class Iterator : public GenericIterator<QSet<int>::const_iterator> 
		{
			friend class NetGroup;
		};	

	public:				
		Iterator get_peer_iterator() const;
		int get_next_peer(Iterator &it) const;
		NetGroupID group_id() const { return _group_id; }
		bool is_alone(int peer_id) const { return _attached_peer_ids.size() == 1 && is_peer_attached(peer_id); }
		bool is_empty() const { return _attached_peer_ids.isEmpty(); }
		bool is_peer_attached(int peer_id) const;
		void print() const;
		int owner() const { return _owner_peer_id; }
		int size() const { return _attached_peer_ids.size(); }	

	private:
		NetGroup() {}
		NetGroup(NetGroupID group_id, int peer_id);
		virtual ~NetGroup();

	private:
		void _attach_peer(int peer_id);
		void _clear();
		void _change_owner(int peer_id) { _owner_peer_id = peer_id; }
		void _detach_peer(int peer_id);
		void _serialise(QDataStream& stream);
		void _unserialise(QDataStream& stream);

	private:
		NetGroupID _group_id;
		int _owner_peer_id;
		QSet<int> _attached_peer_ids;		

		friend class NetGroupManager;
	};

}

#endif //CYMO_NET_GROUP_H