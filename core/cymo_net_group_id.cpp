//Gilles Cadet (April 2010)

#include "cymo_net_group_id.h"

QDataStream &operator<<(QDataStream& stream, const CYMO::NetGroupID& group_id)
{ 
	stream << (int)group_id;
	return stream;
}

QDataStream &operator>>(QDataStream& stream, CYMO::NetGroupID& group_id)
{ 
	stream >> (int &)group_id;
	return stream; 
}