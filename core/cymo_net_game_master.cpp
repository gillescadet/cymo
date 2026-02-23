//Gilles Cadet (August 2009)

#include "cymo_net_game_master.h"
#include "cymo_net_peer.h"

using namespace CYMO;

//NetGameMaster

template<>
NetGameMaster *Singleton<NetGameMaster>::_instance = NULL;

NetGameMaster::NetGameMaster() : 
_net_peer(NetPeer::instance())
{
}

NetGameMaster::~NetGameMaster()
{
}

bool NetGameMaster::startup(int master_port, int max_clients)
{
	return _net_peer->startup(master_port, max_clients + 1, max_clients + 1, true);
}

int NetGameMaster::process()
{
	return _net_peer->process();
}



