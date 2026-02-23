//Gilles Cadet (August 2009)

#ifndef CYMO_NET_GAME_MASTER_H
#define CYMO_NET_GAME_MASTER_H

#include "cymo_core.h"

#include "cymo_singleton.h"

namespace CYMO
{

	class NetPeer;
	
	//NetGameMaster
	class CYMO_CORE_API NetGameMaster : public Singleton<NetGameMaster>
	{
	public:		
		bool startup(int master_port, int max_client);
		NetPeer *peer() { return _net_peer; }
		int process();

	public:
		NetGameMaster();
		virtual ~NetGameMaster();

	private:
		NetPeer *_net_peer;

		friend class Singleton<NetGameMaster>;
	};

}

#endif //CYMO_NET_GAME_MASTER_H