//Gilles Cadet (August 2009)

#ifndef CYMO_NET_GAME_PLAYER_H
#define CYMO_NET_GAME_PLAYER_H

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QString>

namespace CYMO
{
	
	class NetGamePlayerHandler;
	class NetPeer;

	//NetGamePlayer
	class CYMO_CORE_API NetGamePlayer : public Singleton<NetGamePlayer>
	{
	public:
		bool shutdown();
		bool startup();
		bool connect(const QString &master_ip, int master_port, const QString &login);
		bool is_connected() const;
		NetPeer *peer() { return _net_peer; }
		int process();

	private:
		NetGamePlayerHandler *_handler;
		NetPeer *_net_peer;
		QString _login;

	private:
		NetGamePlayer();
		virtual ~NetGamePlayer();

		friend class NetGamePlayerHandler;
		friend class Singleton<NetGamePlayer>;
	};

}

#endif //CYMO_NET_GAME_PLAYER_H