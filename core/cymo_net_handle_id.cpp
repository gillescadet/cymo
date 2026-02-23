//Gilles Cadet (August 2009)

#include "cymo_net_handle_id.h"

QDataStream &operator<<(QDataStream& stream, const CYMO::NetHandleID& handle_id)
{ 
	stream << (int)handle_id;
	return stream;
}

QDataStream &operator>>(QDataStream& stream, CYMO::NetHandleID& handle_id)
{ 
	stream >> (int &)handle_id;
	return stream; 
}