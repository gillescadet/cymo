//Gilles Cadet (November 2009)

#ifndef CYMO_NET_GAME_STREAMER_H
#define CYMO_NET_GAME_STREAMER_H

#include "cymo_core.h"

#include "cymo_singleton.h"

namespace CYMO
{

	class NetGameStreamerHandler;
	class NetPeer;

	//NetGameStreamer
	class CYMO_CORE_API NetGameStreamer : public Singleton<NetGameStreamer>
	{
	public:		
		bool connect(const QString &master_ip, int master_port);
		bool is_connected() const;
		NetPeer *peer() { return _net_peer; }
		int process();
		bool startup(int streamer_port, int max_clients);

	private:
		NetGameStreamer();
		virtual ~NetGameStreamer();
	
	private:
		NetGameStreamerHandler *_handler;
		NetPeer *_net_peer;		

		friend class NetGameStreamerHandler;
		friend class Singleton<NetGameStreamer>;
	};

}

#endif //CYMO_NET_GAME_STREAMER_H