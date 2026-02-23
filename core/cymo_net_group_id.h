//Gilles Cadet (April 2010)

#ifndef CYMO_NET_GROUP_ID_H
#define CYMO_NET_GROUP_ID_H

#include "cymo_core.h"

#include <QDataStream>
#include <QMetaType>

namespace CYMO
{

	//NetGroupID
	class CYMO_CORE_API NetGroupID
	{
	public:	
		static const int UNDEFINED = 0xFFFFFFFF;
		static const int NO_TYPE = 0x0000FFFF;

	public:
		NetGroupID() : _id(UNDEFINED) {}
		NetGroupID(int id) : _id(id) {}
		NetGroupID(int type, int index) : _id((type << 16) | (index & 0xFFFF)) {}
		~NetGroupID() {}

	public:
		operator int() const { return _id; }
		operator int &() { return _id; }

	public:
		bool is_defined() const { return _id != UNDEFINED; }
		int type() const { return _id >> 16; }
		int index() const { return _id & 0xFFFF; }
		int peer_id() const {
			Q_ASSERT_X(type() == NO_TYPE, "NetGroupID::peer_id", "type must not be defined");
			return _id & 0xFFFF; 
		}

	private:
		int _id;
	};	

}

Q_DECLARE_METATYPE(CYMO::NetGroupID)

CYMO_CORE_API QDataStream &operator<<(QDataStream& stream, const CYMO::NetGroupID& group_id);
CYMO_CORE_API QDataStream &operator>>(QDataStream& stream, CYMO::NetGroupID& group_id);

#endif //CYMO_NET_GROUP_ID_H