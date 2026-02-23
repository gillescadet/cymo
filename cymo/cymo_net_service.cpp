//Gilles Cadet (December 2009)

#include "cymo_net_service.h"

#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_event_manager.h"
#include "cymo_group_service_interface.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_client_data_stream.h"
#include "cymo_net_client_group.h"
#include "cymo_net_client_messenger.h"
#include "cymo_net_client_replica.h"
#include "cymo_net_game_player.h"
#include "cymo_net_group.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_object.h"
#include "cymo_net_peer.h"
#include "cymo_system.h"
#include "cymo_world.h"

#ifdef DEBUG_CYMO_SERVICE_SERVICE_STATS
#include "cymo_world_ui.h"
#endif

#include <QStringList>

#define CYMO_NET_SERVICE_MAIN_GROUP_TYPE		0

namespace CYMO
{

	//NetServiceWrapper
	class NetServiceWrapper : public NetServiceInterface
	{
	public:
		NetServiceWrapper(AsynchronousMethodQueue *queue, NetService *service) : ami(queue, service) {}

	public:
		bool connect(QString server_name, int server_port, QString login)
		{
			return ami.invoke(&NetServiceInterface::connect, server_name, server_port, login);
		}
		int get_group_type(QString type_name = "main")
		{
			return ami.invoke(&NetServiceInterface::get_group_type, type_name);
		}
		NetGroupID get_active_group(QString type_name = "main")
		{
			return ami.invoke(&NetServiceInterface::get_active_group, type_name);
		}
		int global_midnight_time()
		{
			return ami.invoke(&NetServiceInterface::global_midnight_time);
		}
		bool is_connected(QString server = "master")
		{
			return ami.invoke(&NetServiceInterface::is_connected, server);
		}
		int player_id(QString name = "")
		{
			return ami.invoke(&NetServiceInterface::player_id, name);
		}
		QString player_name(int id = -1)
		{
			return ami.invoke(&NetServiceInterface::player_name, id);
		}
		
	private:
		AsynchronousMethodInvoker<NetServiceInterface> ami;
	};

}

using namespace CYMO;

//NetService

NetService::NetService(const QString &name) : Service(name),
#ifdef DEBUG_CYMO_SERVICE_SERVICE_STATS
_stat_widget_created(false),
_last_stat_update(0.0f),
_update_count(0),
#endif
_master_connected(false),
_initialised(false),
_started(false),
_processed_message_count(0),
_main_peer_id(-1)
{
	_event_manager = EventManager::instance();
	_event_main_group_add = _event_manager->register_type("main_group_add");
	_event_main_group_del = _event_manager->register_type("main_group_del");
	_event_main_group_open = _event_manager->register_type("main_group_open");
	_event_main_group_close = _event_manager->register_type("main_group_close");
	_wrapper = new NetServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

NetService::~NetService()
{
	_clear();
	delete _wrapper;
}

QStringList NetService::accepted_events()
{
	QStringList accepted_events;
	accepted_events.append("connected");
	accepted_events.append("join_group");
	accepted_events.append("quit_group");
	accepted_events.append("group_update");
	return accepted_events;
}

void NetService::event(Event *event)
{
	if (!_started)
		return;
	if (event->type() == _event_connected) {
		const QString &server_name = event->params().value("server");
		if (server_name != "") {
			_connected_servers.insert(server_name);
			if (server_name == "master")  {
				_master_connected = true;
				_main_peer_id = _net_player->peer()->get_peer_id();
			}
		}
	}
	else if (event->type() == EventManager::instance()->get_type("join_group"))  {
		NetGroupID group_id = event->params().value("group_id", "-1").toInt();		
		if (group_id.type() == CYMO_NET_SERVICE_MAIN_GROUP_TYPE) {
			KeyValueList params;
			params.insert("group_id", qNum(group_id));
			int peer_id = event->params().value("peer_id", "-1").toInt();		
			QStringList messages;
			if (peer_id == _main_peer_id) { //main group open: main player initiative
				_main_group_id = group_id;
				_event_manager->enqueue_event(_event_manager->create_event(_event_main_group_open, params));			
			}
			else if (peer_id >= 0) { 
				NetGroup *group = World::instance()->group_service()->get_attached_group(group_id.type(), _main_peer_id);
				if (group_id == group->group_id()) { 
					QString player = World::instance()->net()->player_name(peer_id);				
					params.insert("player", player);				
					if (group->size() == 2) { //main group open: other player initiative
						_main_group_id = group_id;
						_event_manager->enqueue_event(_event_manager->create_event(_event_main_group_open, params));
					}
					else //main group add
						_event_manager->enqueue_event(_event_manager->create_event(_event_main_group_add, params));
				}
			}
		}
	}
	else if (event->type() == EventManager::instance()->get_type("quit_group")) {
		NetGroupID group_id = event->params().value("group_id", "-1").toInt();
		if (group_id.type() == CYMO_NET_SERVICE_MAIN_GROUP_TYPE) {
			KeyValueList params;		
			params.insert("group_id", qNum(group_id));		
			int peer_id = event->params().value("peer_id", "-1").toInt();
			if (peer_id == _main_peer_id) { //main group close: main player initiative		
				_main_group_id = NetGroupID();
				_event_manager->enqueue_event(_event_manager->create_event(_event_main_group_close));
			}
			else if (peer_id >= 0) {			
				NetGroup *group = World::instance()->group_service()->get_attached_group(group_id.type(), _main_peer_id);
				if (group_id == group->group_id()) { //main group del				
					QString player = World::instance()->net()->player_name(peer_id);
					params.insert("player", player);		
					if (group->size() == 1) { //main group close: other player initiative
						_main_group_id = NetGroupID();
						_event_manager->enqueue_event(_event_manager->create_event(_event_main_group_close, params));
					}
					else //main group del
						_event_manager->enqueue_event(_event_manager->create_event(_event_main_group_del, params));
				}
			}
		}
	}
	else if (event->type() == EventManager::instance()->get_type("group_update")) {
		//TODO: remove peer
	}
}

void NetService::get_statistics(KeyValueList &stats)
{
	stats.insert("processed_message_count", qNum(_processed_message_count));
}

bool NetService::initialise(const KeyValueList &params)
{
	if (_initialised)
		return true;	
	_net_player = NetGamePlayer::instance();	
	NetClientClassFactory *class_factory = NetClientClassFactory::instance();
	//NetClientDataStream
	NetClassSpecific<CYMO::NetClientDataStream> *net_data_stream_class = class_factory->create_class<NetClientDataStream>("NetDataStream");
	net_data_stream_class->register_callback("on_new_block", &NetClientDataStream::on_new_block, NP_HIGH, NR_RELIABLE);
	//NetClientMessenger
	NetClassSpecific<CYMO::NetClientMessenger> *net_messenger_class = class_factory->create_class<NetClientMessenger>("NetMessenger");
	net_messenger_class->register_callback("on_recv_text", &NetClientMessenger::on_recv_text, NP_HIGH, NR_RELIABLE_ORDERED);
	net_messenger_class->register_callback("on_recv_voice", &NetClientMessenger::on_recv_voice, NP_HIGH, NR_UNRELIABLE);
	//NetClientReplica
	NetClassSpecific<CYMO::NetClientReplica> *net_replica_class = class_factory->create_class<NetClientReplica>("NetReplica");
	net_replica_class->register_callback("_on_update", &NetClientReplica::_on_update, NP_HIGH, NR_UNRELIABLE, true);
	//NetClientGroup
	NetClassSpecific<CYMO::NetClientGroup> *net_group_class = class_factory->create_class<NetClientGroup>("NetGroup");
	net_group_class->register_callback("on_create_group", &NetClientGroup::on_create_group, NP_HIGH, NR_RELIABLE_ORDERED);
	net_group_class->register_callback("on_join_group", &NetClientGroup::on_join_group, NP_HIGH, NR_RELIABLE_ORDERED);
	net_group_class->register_callback("on_quit_group", &NetClientGroup::on_quit_group, NP_HIGH, NR_RELIABLE_ORDERED);
	net_group_class->register_callback("on_remove_peer", &NetClientGroup::on_remove_peer, NP_HIGH, NR_RELIABLE_ORDERED);
	net_group_class->register_callback("on_synchronise_type", &NetClientGroup::on_synchronise_type, NP_HIGH, NR_RELIABLE_ORDERED);
	//Events
	_event_connected = EventManager::instance()->get_type("connected");
	_initialised = true;
	return true;
}

bool NetService::is_started() const
{
	return _started;
}

NetServiceInterface *NetService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void NetService::start()
{
	if (!_initialised || _started)
		return;	
	if (!_net_player->startup()) {
		qDebug() << "[NetService::start] Unable to startup net player";
		return;
	}
	_started = true;
}

void NetService::stop()
{
	if (!_initialised || !_started)
		return;	
	_net_player->shutdown();
	_started = false;
}

void NetService::update(float elapsed_time)
{
	if (!_started)
		return;
	_processed_message_count += _net_player->process();
	//stats
#ifdef DEBUG_CYMO_SERVICE_SERVICE_STATS
	_update_count++;	
	_last_stat_update += elapsed_time;
	if (_last_stat_update >= 0.5f) {
		KeyValueList stat_list;
		NetClientHandleFactory::instance()->get_stats(stat_list);
		if (!_stat_widget_created) {
			WorldUI::instance()->create_widget("net_stats", KeyValueList("class", "Stats"));
			_stat_widget_created = true;
		}
		//stat_list.insert("_master_connected", qNum(_master_connected));	
		for (QSet<QString>::const_iterator it = _connected_servers.begin(); it != _connected_servers.end(); ++it)
			stat_list.insert("_" + *it + "_connected", "true");	
		stat_list.insert("_processed_message_count", qNum(_processed_message_count));
		stat_list.insert("_update_count", qNum(_update_count));
		QStringList net_stat = _net_player->peer()->get_stats().split('\n');
		for (int i = 0; i < net_stat.size(); i++)
			stat_list.insert(net_stat[i], "");
		WorldUI::instance()->active_widget("net_stats", "set", stat_list);
		_last_stat_update = 0.0f;
	}
#endif
}

bool NetService::connect(QString server_name, int server_port, QString login)
{
	if (!_initialised)
		return false;
	return _net_player->connect(server_name, server_port, login);
}

bool NetService::is_connected(QString server)
{
	return _connected_servers.contains(server);
}

int NetService::player_id(QString name)
{
	if (_master_connected)
		return _net_player->peer()->get_peer_id(name);
	return -1;

}

QString NetService::player_name(int id)
{
	if (_master_connected) {
		QString player_name = _player_names.value(id, "");
		if (player_name.isEmpty()) {
			player_name = _net_player->peer()->get_peer_name(id);
			_player_names.insert(id, player_name);
		}
		return player_name;
	}
	return QString();

}

void NetService::_clear()
{
}	

int NetService::get_group_type(QString type_name)
{
	if (type_name == "main")
		return CYMO_NET_SERVICE_MAIN_GROUP_TYPE;
	return -1;
}

NetGroupID NetService::get_active_group(QString type_name)
{
	if (type_name == "main")
		return _main_group_id;
	return NetGroupID();
}

int NetService::global_midnight_time()
{
	if (_master_connected)
		return _net_player->peer()->midnight_time();
	return sys->elapsed_time_since_midnight();
}