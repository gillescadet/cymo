//Gilles Cadet (August 2009)

#include "cymo_net_game_player.h"

#include "cymo_net_peer.h"
#include "cymo_net_peer_handler.h"
#include "cymo_event_manager.h"

#include <QtDebug>

#define CYMO_NET_GAME_PLAYER_PREFIX "player#"

//Handler
namespace CYMO
{

	//Handler
	class NetGamePlayerHandler : public NetPeerHandler
	{
	public:
		NetGamePlayerHandler(NetGamePlayer *player) : _player(player), _event_manager(EventManager::instance()), _connexion_master_state(0), _connexion_streamer_state(0)
		{
			_event_type_connected = _event_manager->register_type("connected");
			_event_type_new_player = _event_manager->register_type("new_player");
			_event_type_delete_player = _event_manager->register_type("delete_player");
		}
		virtual ~NetGamePlayerHandler()
		{
		}

	protected:
		void connection_attempt_failed()
		{
		}

		void connection_request_accepted(bool is_master, int id, const QString &name)
		{
			if (is_master) {
				if (!_player->_login.isEmpty())
					NetPeer::instance()->register_peer(_player->_login);
				else
					NetPeer::instance()->register_peer(CYMO_NET_GAME_PLAYER_PREFIX"%1");
			}
			else if (name == "streamer" && _connexion_streamer_state == 1) {
				_event_manager->enqueue_event(_event_manager->create_event(_event_type_connected, KeyValueList("server", "streamer")));
				_connexion_streamer_state = 2;
			}
		}

		void connection_accepted()
		{
			_connexion_master_state = 1;
			//_event_manager->enqueue_event(_event_manager->create_event(_event_type_connected));
		}

		void connection_lost(int remote_peer_id)
		{
		}

		void delete_peer(int id, const QString &name)
		{
			//if (name.indexOf(CYMO_NET_GAME_PLAYER_PREFIX) == 0) {
			if (name != "master" && name != "streamer") {
				KeyValueList keys;
				keys.insert("name", name);
				_event_manager->enqueue_event(_event_manager->create_event(_event_type_delete_player, keys));
			}
		}

		void diconnection_notification()
		{
		}

		void new_incoming_connection(int remote_peer_id, const QString &name)
		{
		}

		void new_peer(int id, const QString &name)
		{
			if (name == "master") {
				if (_connexion_master_state == 1) {
					_event_manager->enqueue_event(_event_manager->create_event(_event_type_connected, KeyValueList("server", "master")));
					_connexion_master_state = 2;
				}
				else if (!_connexion_master_state)
					qWarning() << "[Handler::new_peer] receive master name without master connexion";
			}
			else if (name == "streamer") {
				if (!_connexion_streamer_state) {
					if (!NetPeer::instance()->connect(id))
						qWarning() << "[Handler::new_peer_name] unable to connect to streamer";
					else {
						_connexion_streamer_state = 1;
						qWarning() << "[Handler::new_peer_name] try to connect to streamer";
					}
				}
				else
					qWarning() << "[Handler::new_peer] streamer already in connexion";
			}
			else { //if (name.indexOf(CYMO_NET_GAME_PLAYER_PREFIX) == 0) {
				KeyValueList keys;
				keys.insert("name", name);
				_event_manager->enqueue_event(_event_manager->create_event(_event_type_new_player, keys));
			}
		}

		void register_peer(int remote_peer_id)
		{
		}

	private:
		NetGamePlayer *_player;
		EventManager *_event_manager;
		EventType _event_type_connected;
		EventType _event_type_new_player;
		EventType _event_type_delete_player;
		int _connexion_master_state;
		int _connexion_streamer_state;
	};

}

using namespace CYMO;

//NetGamePlayer

template <>
NetGamePlayer *Singleton<NetGamePlayer>::_instance = NULL;

NetGamePlayer::NetGamePlayer() :
_net_peer(NetPeer::instance())
{
	_handler = new NetGamePlayerHandler(this);
}

NetGamePlayer::~NetGamePlayer()
{
	delete _handler;
}

bool NetGamePlayer::shutdown()
{
	return _net_peer->shutdown();
}

bool NetGamePlayer::startup()
{
	return _net_peer->startup(0, 2);
}

bool NetGamePlayer::connect(const QString &master_ip, int master_port, const QString &login)
{	
#if 0
	bool connected = _net_peer->connect(master_ip, master_port);
	if (connected)
		_net_peer->msleep(500);
	return connected;
#else
	_login = login;
	return _net_peer->connect(master_ip, master_port);
#endif
}

bool NetGamePlayer::is_connected() const
{
	return _net_peer->get_peer_id() > 0;
}

int NetGamePlayer::process()
{
	return _net_peer->process(_handler);
}