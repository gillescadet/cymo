//Gilles Cadet (November 2009)

#ifndef CYMO_NET_MESSAGE_H
#define CYMO_NET_MESSAGE_H

#include "cymo_core.h"

#include "cymo_time64.h"

namespace CYMO
{

	class NetHandle;

	//NetMessage
	class NetMessage
	{
	public:
		NetHandle *sender;
		Time64 send_time;
	};

}

#endif //CYMO_NET_MESSAGE_H