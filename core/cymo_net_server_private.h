//Gilles Cadet (August 2009)

#ifndef CYMO_NET_SERVER_PRIVATE_H
#define CYMO_NET_SERVER_PRIVATE_H

#include "cymo_core.h"

class RakPeerInterface;
class Packet;

namespace CYMO
{	

	//NetServerData
	class NetServerData
	{
	public:
		NetServerData();
		virtual ~NetServerData();

	public:
		Packet *get_packet();
		int process(int max_time);
		void release_packet(Packet *packet);
		bool start(int server_port, int max_clients);

	public:
		bool is_started;

	private:
		bool _on_create_object(Packet *packet);
		bool _on_rpc_call(Packet *packet);

	private:
		RakPeerInterface *_peer;
		int _server_port;
		int _max_clients;		
	};

}

#endif //CYMO_NET_SERVER_PRIVATE_H