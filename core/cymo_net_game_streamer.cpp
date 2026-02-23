//Gilles Cadet (August 2009)

#include "cymo_net_game_streamer.h"

#include "cymo_net_peer.h"
#include "cymo_net_peer_handler.h"

//Handler
namespace CYMO
{

	//Handler
	class NetGameStreamerHandler : public NetPeerHandler
	{
	public:
		NetGameStreamerHandler(NetGameStreamer *streamer) : _streamer(streamer)
		{
		}
		virtual ~NetGameStreamerHandler()
		{
		}

	protected:
		void connection_attempt_failed()
		{
		}

		void connection_request_accepted(bool is_master, int id, const QString &name)
		{
			if (is_master)
				NetPeer::instance()->register_peer("streamer");
		}

		void connection_accepted()
		{
		}

		void connection_lost(int remote_peer_id)
		{
		}

		void delete_peer(int id, const QString &name)
		{
		}

		void diconnection_notification()
		{
		}

		void new_incoming_connection(int remote_peer_id, const QString &name)
		{
		}

		void new_peer(int id, const QString &name)
		{
		}

		void register_peer(int remote_peer_id)
		{
		}

	private:
		NetGameStreamer *_streamer;
	};

}

using namespace CYMO;


//NetGameStreamer

template <>
NetGameStreamer *Singleton<NetGameStreamer>::_instance = NULL;

NetGameStreamer::NetGameStreamer() :
_net_peer(NetPeer::instance())
{
	_handler = new NetGameStreamerHandler(this);
}

NetGameStreamer::~NetGameStreamer()
{
	delete _handler;
}

bool NetGameStreamer::connect(const QString &master_ip, int master_port)
{
	return _net_peer->connect(master_ip, master_port);
}

bool NetGameStreamer::is_connected() const
{
	return _net_peer->get_peer_id() > 0;
}


bool NetGameStreamer::startup(int streamer_port, int max_clients)
{
	return _net_peer->startup(streamer_port, max_clients + 1, max_clients, false);
}

int NetGameStreamer::process()
{
	return _net_peer->process(_handler);
}