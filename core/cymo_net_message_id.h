//Gilles Cadet (August 2009)

#ifndef CYMO_NET_MESSAGE_ID_H
#define CYMO_NET_MESSAGE_ID_H

namespace CYMO
{
	enum CYMO_CORE_API NetMessageID
	{		
		NM_REGISTER_PEER,
		NM_NEW_PEER,
		NM_DELETE_PEER,
		NM_SET_PEER_ID,
		NM_PING,
		NM_PONG,
		NM_CREATE_OBJECT,
		NM_DESTROY_OBJECT,
		NM_RPC_CALL
	};
}

#endif //CYMO_NET_MESSAGE_ID_H
