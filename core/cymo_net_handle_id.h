//Gilles Cadet (August 2009)

#ifndef CYMO_HANDLE_ID_H
#define CYMO_HANDLE_ID_H

#include "cymo_core.h"

#include <QDataStream>

namespace CYMO
{

	//NetHandleID
	class CYMO_CORE_API NetHandleID
	{
	public:	
		static const int UNDEFINED = 0xFFFFFFFF;
		static const int PEER_ID_BIT_COUNT = 10;
		static const int MAX_PEER_ID = 1 << PEER_ID_BIT_COUNT;
		static const int MAX_INDEX = 1 << (32 - PEER_ID_BIT_COUNT);
		static const int PEER_ID_MASK = MAX_PEER_ID - 1;
		static const int INDEX_MASK = MAX_INDEX - 1;
	
	public:
		NetHandleID() { _id = UNDEFINED; }
		NetHandleID(int id) { _id = id; }
		NetHandleID(int peer_id, int index) 
		{ 
			_id = (peer_id & PEER_ID_MASK) | ((index & INDEX_MASK) << PEER_ID_BIT_COUNT);
		}
		~NetHandleID() {}

	public:
		operator int() const { return _id; }
		operator int &() { return _id; }

	public:
		int peer_id() const { return _id & PEER_ID_MASK; }
		bool is_defined() const { return _id != UNDEFINED; }
		int index() const { return (_id >> PEER_ID_BIT_COUNT) & INDEX_MASK; }

	private:
		int _id;
	};

}
	
CYMO_CORE_API QDataStream &operator<<(QDataStream& stream, const CYMO::NetHandleID& handle_id);
CYMO_CORE_API QDataStream &operator>>(QDataStream& stream, CYMO::NetHandleID& handle_id);

#endif //CYMO_handle_id_H