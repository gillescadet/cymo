//Gilles Cadet (September 2009)

#include "cymo_net_peer.h"
#include "cymo_net_peer_private.h"

#include "cymo_net_message_id.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_object.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_handle.h"
#include "cymo_net_peer_handler.h"
#include "cymo_system.h"

#include <QBuffer>
#include <QDate>
//#include <QHostInfo>
#include <QtDebug>
#include <QUuid>
#include <QUrl>

#include "RakNetworkFactory.h"
#include "RakNetStatistics.h"
#include "RakNetVersion.h"
#include "RakSleep.h"
#include "MessageIdentifiers.h"

#define CYMO_NET_PEER_LOG_HOST_NAME		"test.eyedbox.com"
#define CYMO_NET_PEER_LOG_SCRIPT		"/log/log.php"
#define CYMO_NET_PEER_MAX_LOG_SIZE		50

//#define CYMO_NET_PEER_DISABLE_LOG

//#define CYMO_NET_PEER_DATA_CHECK_OVERFLOW
//#define DEBUG_NET_PEER
//#define DEBUG_NET_PEER_DELETE

//hack for reset midnight time to 0 when: 
// - for the master: the first peer connection is incoming
// - for a peer: the application start
#define HACK_CYMO_NET_PEER_MIDNIGHT_TIME 

namespace CYMO
{

	//PacketWriter
	class PacketWriter
	{
	public:
		PacketWriter() : buf_out(&ba), ds(&buf_out)
		{
			buf_out.open(QIODevice::WriteOnly);
		}


	public:
		QByteArray ba;
		QBuffer buf_out;		
		QDataStream ds;
	};

	//PacketReader
	class PacketReader
	{
	public:
		PacketReader(Packet *packet) : ba((char *)packet->data, (packet->bitSize + 7) >> 3), buf_in(&ba), ds(&buf_in)
		{
			buf_in.open(QIODevice::ReadOnly);
		}

	public:
		QByteArray ba;
		QBuffer buf_in;
		QDataStream ds;
	};

}

using namespace CYMO;

//NetPeerData

NetPeerData::NetPeerData() : 
started(false),
peer_id(-1),
_ping_count(0),
_master_address(UNASSIGNED_SYSTEM_ADDRESS),
_midnight_time_offset(INT_MAX),
_peer_unique_index(0),
_tcp_log(NULL),
_http_log(NULL),
_last_log_time(sys->elapsed_time()),
_last_process_log_time(sys->elapsed_time())
{
	qWarning() << QString("NetPeerData: RakNet Version ") + RAKNET_VERSION  + 
		", Date " + RAKNET_DATE +
		", Protocol " + qNum(RAKNET_PROTOCOL_VERSION);
	if (_connect_to_log(CYMO_NET_PEER_LOG_HOST_NAME))
		qDebug() << "[NetPeerData::NetPeerData] log enabled";
	else
		qWarning() << "[NetPeerData::NetPeerData] log disabled";
#ifdef CYMO_NET_PEER_PRIVATE_TCP
	_remote_sa = UNASSIGNED_SYSTEM_ADDRESS;
	_tcp = new PacketizedTCP();
	_overflow_detected = false;
	qWarning() << QString("NetPeerData: TCP interface");
#else
	_reset_stats();
	_udp = RakNetworkFactory::GetRakPeerInterface();	
	qWarning() << QString("NetPeerData: UDP interface");
#endif
#ifdef HACK_CYMO_NET_PEER_MIDNIGHT_TIME
	//sys->set_midnight_offset(-sys->elapsed_time_since_midnight());
#endif
}

NetPeerData::~NetPeerData()
{
	if (started)
		shutdown();
#ifdef CYMO_NET_PEER_PRIVATE_TCP
	//Gilles Cadet (November 2009)
	//BUG: cause the process to remain in memory after deletetion (like UDP)
	//delete _tcp;
#else
	//Gilles Cadet (September 2009)
	//BUG: cause the process to remain in memory after deletetion
	//RakNetworkFactory::DestroyRakPeerInterface(_udp);
#endif
	QList<NetPeerAddress *> all_addresses = _peer_addresses.values();
	for (int i = 0; i < all_addresses.size(); i++)
		delete all_addresses[i];
	//log
	if (_http_log)
		delete _http_log;
	if (_tcp_log)
		delete _tcp_log;
}

bool NetPeerData::shutdown()
{
	if (!started) {
		qWarning("[NetPeerData::start] Peer is not started");
		return false;
	}
	_udp->Shutdown(500);
	started = false;
	return true;
}

bool NetPeerData::startup(int server_port, int max_connexions, int max_clients, bool master, QString server_ip)
{	
	if (started) {
		qWarning("[NetPeerData::start] Peer is already started");
		return false;
	}
#ifdef CYMO_NET_PEER_PRIVATE_TCP
	is_server = _tcp->Start(server_port, max_clients);
	if (!is_server) 
		qCritical("NetPeerData startup problem");
	else if (master) 
		peer_id = 0;
	_overflow_checked_time = 0;
#else
	const char *local_ip = _udp->GetLocalIP(0); //need to be called before
	const unsigned int ip_count = _udp->GetNumberOfAddresses();	
	const char *force_ip = local_ip;
	if (ip_count == 0) {
		qCritical() << "No local IP";
		if (master) {
			char ip[256];
			printf("Give me an address please?\n>");
			gets(ip);
			if (ip[0])
				force_ip = ip;
		}
	}
	else {
		bool is_local = strcmp(force_ip, "127.0.0.1") == 0;
		for (int i = 0; i < ip_count; i++) {			
			if (is_local && strcmp(_udp->GetLocalIP(i), "127.0.0.1")) { //choose this one
				force_ip = _udp->GetLocalIP(i);
				is_local = false;
			}
			qDebug() << "Local IP #" + qNum(i) + " " + _udp->GetLocalIP(i);
		}
	}
	SocketDescriptor sd(server_port, force_ip);
	started = _udp->Startup(max_connexions, 10, &sd, 1);
	if (!started) {
		qCritical("NetPeerData startup problem");
		return false;
	}
	_udp->SetMaximumIncomingConnections(max_clients);
	if (master) { //self registration
		peer_id = 0;
		_master_address = _udp->GetExternalID(UNASSIGNED_SYSTEM_ADDRESS);		
		NetPeerAddress *pa = new NetPeerAddress("master", _master_address, _udp->GetGuidFromSystemAddress(_master_address));
		_insert_peer_address(peer_id, pa);
		_peer_names.insert(pa->name, peer_id);
		qDebug() << "Master started on " + QString(force_ip) + ":" + qNum(server_port);
	}
	//active occasionnal ping: seems necessary for TimeStamping
	_udp->SetOccasionalPing(true);
#endif
#ifndef CYMO_NET_PEER_DISABLE_LOG
	KeyValueList params;
	params.insert("action", "startup");
	//params.insert("local_host", QHostInfo::localHostName());
	params.insert("local_ip", local_ip);	
	params.insert("force_ip", force_ip);	
	params.insert("server", master ? "master" : "streamer");	
	params.insert("server_ip", server_ip);	
	params.insert("server_port", qNum(server_port));	
	log(params);
#endif
	return true;
}

bool NetPeerData::connect(const QString &server_ip, int server_port)
{
	if (!started) {
		qWarning("[NetPeerData::connect] Peer must be started before");
		return false;
	}
#ifdef CYMO_NET_PEER_PRIVATE_TCP
	is_client = _tcp->Start(0, 1);
	if (!is_client) 
		qCritical("NetPeerData startup problem");
	else {
		_tcp->Connect(server_ip.toAscii(), server_port, false);
		is_client = true;
	}
#else
	if (!_udp->Connect(server_ip.toAscii(), server_port, 0, 0)) {
		qCritical("NetPeerData connect problem");
		return false;
	}
#endif
#ifndef CYMO_NET_PEER_DISABLE_LOG
	KeyValueList params;
	params.insert("action", "connect");
	params.insert("server_ip", server_ip);	
	params.insert("server_port", qNum(server_port));	
	log(params);
#endif
	return true;
}

void NetPeerData::_process_log(int max_time)
{
#ifdef CYMO_NET_PEER_DISABLE_LOG
	return;
#else
	const int loop_start_time = sys->elapsed_time();
	if (!_http_log || loop_start_time - _last_process_log_time < 100)
		return;	
	_last_process_log_time = loop_start_time;
	if (loop_start_time - _last_log_time > 60000) {
		log(KeyValueList("action", "keep_alive"));
		_last_log_time = loop_start_time;
	}
	bool need_process_again;
	do {
		need_process_again = false;
		//post
		if (!_logs.isEmpty() && !_http_log->IsBusy()) {
			_mutex_log.lock();
			KeyValueList params(_logs.dequeue());
			_mutex_log.unlock();
			QByteArray post_query = CYMO_NET_PEER_LOG_SCRIPT;
			QUrl url;
			url.addQueryItem("log", _log_id);
			url.addQueryItem("date", QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
			post_query += "?" + url.encodedQuery();
			_http_log->Post(post_query.data(), params.to_data().data(), "application/x-www-form-urlencoded");
			qDebug() << "[NetPeerData::_process_log] " + post_query + ", remaining size " + qNum(_logs.size());
			need_process_again = true;
		}
		//receive
		Packet *packet = _tcp_log->Receive();
		if (packet) {
			//qDebug() << "[NetPeerData::_process_log] ProcessTCPPacket";
			_http_log->ProcessTCPPacket(packet);
			_tcp_log->DeallocatePacket(packet);
			need_process_again = true;
		}
		if (_http_log->HasRead()) {
			//qDebug() << "[NetPeerData::_process_log] Read";
			_http_log->Read();
			need_process_again = true;
		}
		//update
		//qDebug() << "[NetPeerData::_process_log] Update";
		_http_log->Update();
	} while (need_process_again && (sys->elapsed_time() - loop_start_time) < max_time);
#endif
}

int NetPeerData::process(NetPeerHandler *handler, int max_time)
{
	_process_log(max_time);
	const int loop_start_time = sys->elapsed_time();
#ifdef CYMO_NET_PEER_DATA_CHECK_OVERFLOW
	if (loop_start_time - _overflow_checked_time > 1000) { //check bandwidth usage every second
		RakNetStatistics *stats = _udp->GetStatistics(UNASSIGNED_SYSTEM_ADDRESS);
		if (!stats->isInSlowStart && stats->bandwidthExceeded) { //overflow detected
			if (!_overflow_detected) {
				qWarning() << "[NetPeerData::process] overflow detected";
				_overflow_detected = true;
			}
			msleep(100);		
			return 0;
		}
		_overflow_checked_time = loop_start_time;
	}
	if (_overflow_detected) {
		qWarning() << "[NetPeerData::process] overflow resolved";
		_overflow_detected = false;
	}
#endif
	int packet_count = 0;	
	do 
	{
#ifdef CYMO_NET_PEER_PRIVATE_TCP
		SystemAddress sa;
		sa = _tcp->HasNewIncomingConnection(); //same as ID_NEW_INCOMING_CONNECTION
		if (sa != UNASSIGNED_SYSTEM_ADDRESS) { 
			_remote_sa = sa;
			qWarning("NetPeerData: A connection is incoming.");
			Packet simple_packet;
			simple_packet.systemAddress = sa;
			if (!_on_new_peer_id(&simple_packet, _get_peer_id(sa.ToString())))
				qWarning("NetPeerData: Send peer ID failed");
			break;
		}
		sa = _tcp->HasLostConnection(); //same as ID_CONNECTION_LOST
		if (sa != UNASSIGNED_SYSTEM_ADDRESS) {
			qWarning("NetPeerData: A client lost the connection.");
			break;
		}
		sa = _tcp->HasFailedConnectionAttempt(); //same as ID_CONNECTION_ATTEMPT_FAILED
		if (sa != UNASSIGNED_SYSTEM_ADDRESS) { 
			qWarning("NetPeerData: Our connection request cannot be completed due to inability to connect.");
			break;
		}
		sa = _tcp->HasCompletedConnectionAttempt(); //same as ID_CONNECTION_REQUEST_ACCEPTED
		if (sa != UNASSIGNED_SYSTEM_ADDRESS) { 
			qWarning("NetPeerData: Our connection request has been accepted.");
			break;
		}	
		Packet *packet = _tcp->Receive();
#else
		Packet *packet = _udp->Receive();
#endif
		if (!packet) 
			break;
		_received_byte_count_by_id[packet->data[0]] += (packet->bitSize + 7) >> 3;
		_received_packet_count_by_id[packet->data[0]]++;
		Time64 packet_time = sys->current_time();
		unsigned char *original_packet_data = packet->data;
		const int original_packet_bit_size = packet->bitSize;
		while (1) { //loop to decode time stamp if needed.
			switch (packet->data[0])
			{
			case ID_REMOTE_DISCONNECTION_NOTIFICATION:
				qWarning("NetPeerData: Another client has disconnected.");
				break;
			case ID_REMOTE_CONNECTION_LOST:
				qWarning("NetPeerData: Another client has lost the connection.");
				break;
			case ID_REMOTE_NEW_INCOMING_CONNECTION:
				qWarning("NetPeerData: Another client has connected.");
				break;
			case ID_CONNECTION_ATTEMPT_FAILED:
				if (handler)
					handler->connection_attempt_failed();
				else
					qWarning("NetPeerData: Our connection request cannot be completed due to inability to connect.");
				break;
			case ID_ALREADY_CONNECTED:
				qWarning("NetPeerData: Sent a connect request to a system we are currently connected to.");
				break;
			case ID_CONNECTION_REQUEST_ACCEPTED:			
				{
					bool is_master = false;					
					int remote_peer_id;
					NetPeerAddress *pa;
					QString remote_peer_name = "";
					if (_master_address == UNASSIGNED_SYSTEM_ADDRESS) { //the first connection is always with the master address
						_master_address = packet->systemAddress;
						is_master = true;
						remote_peer_id = 0;
						remote_peer_name = "master";
					}
					else {
						remote_peer_id = _find_peer_id(packet->guid.ToString());
						NetPeerAddress *pa = _get_peer_address(remote_peer_id);
						if (pa) {
							remote_peer_name = pa->name;
							pa->connected = true;
						}
					}					
					if (handler)
						handler->connection_request_accepted(is_master, remote_peer_id, _get_peer_address(remote_peer_id)->name);
					else
						qWarning("NetPeerData: Our connection request has been accepted.");
				}
				break;							 
			case ID_NEW_INCOMING_CONNECTION:
				qWarning() << "NetPeerData: A connection is incoming: ip " + QString(packet->systemAddress.ToString()) + 
					", guid " + QString(packet->guid.ToString());
				if (peer_id == 0) {	
					_peer_unique_index++;
#ifdef HACK_CYMO_NET_PEER_MIDNIGHT_TIME
					if (_peer_addresses.size() == 2) { //for the peer...
						sys->set_midnight_time(0);
						qDebug() << "NetPeerData: Reset midnight time : " + qNum(sys->elapsed_time_since_midnight()) + " ms";						
					}
#endif
					const int remote_peer_id = _get_peer_id(packet->guid.ToString());
					if (!_on_new_peer_id(packet, remote_peer_id))
						qWarning("NetPeerData: On new peer failed");
					else {					
						if (!_send_peer_names(packet)) //send all registred peer names
							qWarning("NetPeerData: Send peer names failed");
						else if (handler)
							handler->new_incoming_connection(remote_peer_id, _get_peer_address(remote_peer_id)->name);
					}
				}
				else {
					const int remote_peer_id = _find_peer_id(packet->guid.ToString());
					NetPeerAddress *pa =  remote_peer_id < 0 ? NULL : _get_peer_address(remote_peer_id);
					if (remote_peer_id < 0 || !pa)
						qWarning("NetPeerData: not registred peer");
					else {
						pa->connected = true;
						if (handler) 
							handler->new_incoming_connection(remote_peer_id, pa->name);
					}
				}
				break;
			case ID_NO_FREE_INCOMING_CONNECTIONS:
				qWarning("NetPeerData: The server is full.");
				break;
			case ID_DISCONNECTION_NOTIFICATION:
				if (handler)
					handler->diconnection_notification();
				else
					qWarning("NetPeerData: A client has disconnected.");
				break;
			case ID_CONNECTION_LOST:
				{
					if (peer_id == 0) {				
						const int remote_peer_id = _get_peer_id(packet->guid.ToString());
						if (!_on_lost_connection(remote_peer_id))
							qWarning("NetPeerData: Lost connection failed");
						else {
							qWarning("NetPeerData: A client lost the connection.");
							if (handler)
								handler->connection_lost(remote_peer_id);				
						}
					}
					else if (handler)
						handler->connection_lost(-1);				
				}
				break;
			case ID_TIMESTAMP: 
				{
					packet_time = _read_packet_time(packet);
					const int byte_offset = sizeof(MessageID) + sizeof(RakNetTime);
					packet->data += byte_offset;
					packet->bitSize -= byte_offset << 3;
					continue; //second loop
				}
			case ID_USER_PACKET_ENUM + NM_REGISTER_PEER:
				{
					Q_ASSERT_X(peer_id == 0, "NetPeerData::process", "registration server is not the master");
					const int remote_peer_id = _get_peer_id(packet->guid.ToString());
					if (!_on_register_peer(packet, remote_peer_id))
						qWarning("NetPeerData: Register server failed");
					else if (!_broadcast_peer_name(remote_peer_id))
						qWarning("NetPeerData: Broadcast peer registration failed");
					else if (handler)
						handler->register_peer(remote_peer_id);
				}
				break;
			case ID_USER_PACKET_ENUM + NM_NEW_PEER:
				if (!_on_new_peer(packet, handler))
					qWarning() << "NetPeerData: New peer failed";
				break;
			case ID_USER_PACKET_ENUM + NM_DELETE_PEER:
				if (!_on_delete_peer(packet, handler))
					qWarning() << "NetPeerData: Delete peer failed";
				break;
			case ID_USER_PACKET_ENUM + NM_SET_PEER_ID:
				if (_on_set_peer_id(packet)) {
					if (handler)
						handler->connection_accepted();
					qDebug() << "NetPeerData: Receive peer ID #" + qNum(peer_id) + " after " + qNum(sys->elapsed_time()) + " ms";
					ping();
				}
				else
					qWarning("NetPeerData: Set peer ID failed");
				break;
			case ID_USER_PACKET_ENUM + NM_PING:
				if (!_on_ping(packet))
					qWarning("NetPeerData: Pong failed");
				break;
			case ID_USER_PACKET_ENUM + NM_PONG:
				if (!_on_pong(packet))
					qWarning("NetPeerData: Pong failed");
				else if (_ping_count < 4)
					ping();
				break;
			case ID_USER_PACKET_ENUM + NM_CREATE_OBJECT:
				if (!_on_create_object(packet))
					qWarning("NetPeerData: Object creation failed");
				break;
			case ID_USER_PACKET_ENUM + NM_DESTROY_OBJECT:
				if (!_on_destroy_object(packet))
					qWarning("NetPeerData: Object destruction failed");
				break;
			case ID_USER_PACKET_ENUM + NM_RPC_CALL:
				if (!_on_rpc_call(packet, packet_time))
					qWarning("NetPeerData: RPC call failed");
				break;
			default:
				qWarning() << "NetPeerData: Message with identifier " << qNum(packet->data[0]) << " has arrived.";
				break;
			}
			//only one loop -> no time stamp
			break;
		}
		packet->data = original_packet_data;
		packet->bitSize = original_packet_bit_size;
#ifdef CYMO_NET_PEER_PRIVATE_TCP
		_tcp->DeallocatePacket(packet);
#else
		_udp->DeallocatePacket(packet);
#endif
		packet_count++;
	} while ((sys->elapsed_time() - loop_start_time) < max_time);
	return packet_count;
}

bool NetPeerData::_on_lost_connection(int remote_peer_id)
{
	//TODO: remove all client handles
	NetServerHandleFactory::instance()->remove_peer(remote_peer_id);
	//TODO: remove all id/name referencs
	const NetPeerAddress *peer_address = get_peer_address(remote_peer_id);
	if (!peer_address) {
		qWarning() << "[NetPeerData::_on_lost_connection] peer address not found for " + qNum(remote_peer_id);
		return false;
	}	
	_remove_peer_address(remote_peer_id);
	_peer_names.remove(peer_address->name);
	delete peer_address;
	//TODO: notify all clients
	//send delete peer: msg_id, peer_id
	PacketWriter pw;
	const MessageID msg_id = ID_USER_PACKET_ENUM + NM_DELETE_PEER;	
	pw.ds << msg_id;
	pw.ds << remote_peer_id;
	return broadcast_data(pw.buf_out.data(), NP_HIGH, NR_RELIABLE, 0);
}

int NetPeerData::lowest_ping()
{
	if (_master_address == UNASSIGNED_SYSTEM_ADDRESS)
		return -1;
	return _udp->GetLowestPing(_master_address);
}

bool NetPeerData::register_peer(const QString &name)
{
	if (_master_address == UNASSIGNED_SYSTEM_ADDRESS)
		return false;
	//encode packet: msg_id, peer_name, midnight_time
	PacketWriter pw;
	const MessageID msg_id = ID_USER_PACKET_ENUM + NM_REGISTER_PEER;
	pw.ds << msg_id;
	pw.ds << name;
	return send_data(pw.buf_out.data(), NP_HIGH, NR_RELIABLE, 0, _master_address);
}

bool NetPeerData::send_create_object(NetHandleID handle_id, const QString &ressource_name, int channel, const SystemAddress &sa)
{
	//encode packet: msg_id, handle_id, res_name
	PacketWriter pw;
	const MessageID msg_id = ID_USER_PACKET_ENUM + NM_CREATE_OBJECT;
	pw.ds << msg_id;
	pw.ds << handle_id;
	pw.ds << ressource_name;	
	return send_data(pw.buf_out.data(), NP_HIGH, NR_RELIABLE_ORDERED, channel, sa);
}

bool NetPeerData::send_destroy_object(NetHandleID handle_id, int channel, const SystemAddress &sa)
{
	//encode packet: msg_id, handle_id
	PacketWriter pw;
	const MessageID msg_id = ID_USER_PACKET_ENUM + NM_DESTROY_OBJECT;
	pw.ds << msg_id;
	pw.ds << handle_id;
	return send_data(pw.buf_out.data(), NP_HIGH, NR_RELIABLE_ORDERED, channel, sa);
}

bool NetPeerData::_on_delete_peer(Packet *packet, NetPeerHandler *handler)
{
	//decode packet: msg_id, timestamp
	PacketReader pr(packet);
	MessageID msg_id;
	int peer_id;
	pr.ds >> msg_id;
	pr.ds >> peer_id;
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_on_delete_peer", "datastream error");
	//TODO: remove all client handles
	NetServerHandleFactory::instance()->remove_peer(peer_id);
	//TODO: remove all id/name referencs
	const NetPeerAddress *peer_address = get_peer_address(peer_id);
	if (!peer_address) {
		qWarning() << "[NetPeerData::_on_delete_peer] peer address not found for " + qNum(peer_id);
		return false;
	}	
	_remove_peer_address(peer_id);
	QString peer_name = peer_address->name;
	_peer_names.remove(peer_name);
	delete peer_address;
#ifdef DEBUG_NET_PEER_DELETE
	qWarning() << "[NetPeerData::_on_delete_peer] delete peer " + qNum(peer_id) + ", " + peer_name;
#endif
	if (handler)
		handler->delete_peer(peer_id, peer_name);
	return true;
}

Time64 NetPeerData::_read_packet_time(Packet *packet)
{
	//decode packet: msg_id, timestamp
	PacketReader pr(packet);
	MessageID msg_id;
	Time64 timestamp;
	pr.ds >> msg_id;
	pr.ds >> timestamp;
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_read_packet_time", "datastream error");
	return timestamp;
}

bool NetPeerData::_check_peer_registration(int peer_id, const Packet *packet)
{
	NetPeerAddress *pa = _get_peer_address(peer_id);
	if (!pa) {
		qWarning() << "[NetPeerData::_check_peer_registration] not registred peer " + qNum(peer_id);
		return false;
	}
	if (pa->guid != packet->guid) {
		qWarning() << "[NetPeerData::_check_peer_registration] bad peer " + qNum(peer_id) + 
			", stored ip " + pa->system_address.ToString() + 
			", claimed ip " + packet->systemAddress.ToString() + 
			", stored guid " + pa->guid.ToString() + 
			", claimed guid " + packet->guid.ToString();
		return false;
	}
	if (pa->system_address != packet->systemAddress) {
		qDebug() << "[NetPeerData::_check_peer_registration] update address for " + qNum(peer_id) + 
			", stored ip " + pa->system_address.ToString() + 
			", real ip " + packet->systemAddress.ToString();
		pa->system_address = packet->systemAddress;
	}
	return true;
}

bool NetPeerData::_connect_to_log(const QByteArray &host_name)
{
#ifdef CYMO_NET_PEER_DISABLE_LOG
	return false;
#else
	_tcp_log = new TCPInterface();
	if (!_tcp_log->Start(0, 64)) {
		delete _tcp_log;
		_tcp_log = NULL;
		return false;
	}
	_http_log = new HTTPConnection();    
	_http_log->Init(_tcp_log, host_name.data());
	_log_id = QUuid::createUuid().toString();
	return true;
#endif
}

void NetPeerData::log(const KeyValueList &params)
{
#ifdef CYMO_NET_PEER_DISABLE_LOG
	return;
#else
	if (!_http_log)
		return;	
	_mutex_log.lock();
	if (_logs.size() > CYMO_NET_PEER_MAX_LOG_SIZE)
		_logs.dequeue();
	_logs.enqueue(params);
	_mutex_log.unlock();
	_last_log_time = sys->elapsed_time();
#endif
}

bool NetPeerData::_on_create_object(Packet *packet)
{
	//decode packet: msg_id, handle_id, res_name
	PacketReader pr(packet);
	MessageID msg_id;
	NetHandleID handle_id;
	QString ressource_name;
	pr.ds >> msg_id;
	pr.ds >> handle_id;
	pr.ds >> ressource_name;
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_on_create_object", "datastream error");
	if (!_check_peer_registration(handle_id.peer_id(), packet))
		return false;
	//create object
	return NetServerHandleFactory::instance()->create_handle(handle_id, ressource_name) != NULL;
}

bool NetPeerData::_on_destroy_object(Packet *packet)
{
	//decode packet: msg_id, handle_id
	PacketReader pr(packet);
	MessageID msg_id;
	NetHandleID handle_id;
	pr.ds >> msg_id;
	pr.ds >> handle_id;
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_on_destroy_object", "datastream error");
	if (!_check_peer_registration(handle_id.peer_id(), packet))
		return false;
	//create object
	NetHandle *nh = NetServerHandleFactory::instance()->get_handle(handle_id);
	if (!nh) {
		qCritical() << "[NetPeerData::_on_destroy_object] unknown handle id (peer " + 
			qNum(handle_id.peer_id()) + ", index " + qNum(handle_id.index()) + ")";
		return false;
	}
	NetServerHandleFactory::instance()->destroy_handle(nh);
	return true;
}

static void _dump(const char *data, int size)
{
	char *s = (char *)alloca(size*3);
	*s = 0;
	for (int i = 0; i < size; i++) {
		if (i > 0)
			strcat(s, ",");
		char code[4];
		sprintf(code , "%02X", (unsigned char)data[i]);
		strcat(s, code);
	}
	qDebug() << "B:" + QString(s);
	for (int i = 0; i < size; i++)
		s[i] = data[i] ? data[i] : ' ';
	s[size] = 0;
	qDebug() << "C:" + QString(s);
}

static void _dump_recv(Packet *packet)
{
	const int size = (packet->bitSize + 7) >> 3;
	qDebug() << "Recv " + qNum(size) +  " bytes";
	_dump((char *)packet->data, size);
}

static void _dump_send(const QByteArray &ba)
{
	qDebug() << "Send " + qNum(ba.size()) + " bytes";
	_dump(ba.data(), ba.size());
}

bool NetPeerData::_on_rpc_call(Packet *packet, Time64 time)
{
#if 0
	_dump_recv(packet);
#endif
	//decode packet: msg_id, handle_id, method_index, signature, params
	PacketReader pr(packet);
	MessageID msg_id;
	NetHandleID handle_id;
	unsigned char method_index;
	QByteArray signature;
	pr.ds >> msg_id;
	pr.ds >> handle_id;
	pr.ds >> method_index;
	if (method_index & 0x80) //use signature
		pr.ds >> signature;
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_on_rpc_call", "datastream error");
	//call object method
	NetHandle *nh;
	if (handle_id.peer_id() == peer_id) //RPC reply
		nh = NetClientHandleFactory::instance()->get_handle(handle_id);
	else { //RPC call
		if (!_check_peer_registration(handle_id.peer_id(), packet))
			return false;
		nh = NetServerHandleFactory::instance()->get_handle(handle_id);
	}
	if (!nh) {
		qCritical() << "[NetPeerData::_on_rpc_call] peer " + qNum(peer_id) + ", unknown handle id (peer " + 
			qNum(handle_id.peer_id()) + ", index " + qNum(handle_id.index()) + ")";
		return false;
	}
	return nh->on_call(signature, method_index, time, pr.ds, (packet->bitSize+7)>>3) >= 0;
}

int NetPeerData::_on_rpc_reply(Packet *packet)
{
	return 0;
}

bool NetPeerData::_on_set_peer_id(Packet *packet)
{
	//decode packet: msg_id, peer_id
	PacketReader pr(packet);
	MessageID msg_id;
	int midnight_time;
	pr.ds >> msg_id;
	pr.ds >> peer_id;
	pr.ds >> midnight_time;	
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_on_set_peer_id", "datastream error");
	_update_midnight_time(midnight_time);
#ifdef DEBUG_NET_PEER
	qDebug() << "[NetPeerData::_on_set_peer_id] receive new peer id " + qNum(peer_id);
#endif
	return true;
}

void NetPeerData::_update_midnight_time(int remote_midnight_time)
{
	const int new_midnight_time_offset = remote_midnight_time - sys->elapsed_time_since_midnight();
	static const int half_day = 12 * 60 * 60 * 1000;
	if (abs(new_midnight_time_offset - _midnight_time_offset) > half_day) //init and midnight workaround
		_midnight_time_offset = new_midnight_time_offset;
	else
		_midnight_time_offset = __min(new_midnight_time_offset, _midnight_time_offset);
	qDebug() << "[NetPeerData::_update_midnight_time] midnight offset " + qNum(_midnight_time_offset) + " ms";
}

int NetPeerData::midnight_time() const
{
	if (_midnight_time_offset == INT_MAX)
		return sys->elapsed_time_since_midnight();
	static const int one_day = 24 * 60 * 60 * 1000;
	int midnight_time = (sys->elapsed_time_since_midnight() + _midnight_time_offset) % one_day;
	if (midnight_time < 0)
		midnight_time += one_day;
	return midnight_time;
}

bool NetPeerData::_send_peer_names(Packet *packet)
{
	//send peer name: msg_id, peer_id, peer_name, peer_ip, peer_port, peer_guid64, midnight_time
	const MessageID msg_id = ID_USER_PACKET_ENUM + NM_NEW_PEER;	
	//need an ordered list
	//for (QHash<QString, int>::iterator it = _peer_names.begin(); it != _peer_names.end(); it++) {
		//const int peer_id = it.value();
		//const NetPeerAddress *pa = get_peer_address(peer_id);
		//if (pa) {
	for (QMap<int, NetPeerAddress *>::iterator it = _peer_addresses.begin(); it != _peer_addresses.end(); it++) {
		const int peer_id = it.key();
		const NetPeerAddress *pa = it.value();
		if (!pa->name.isEmpty()) {
			QByteArray ip;
			int port;
			pa->get_ip_port(ip, port);
			quint64 guid64 = pa->guid.g;
			PacketWriter pw;	
			const int midnight_time = sys->elapsed_time_since_midnight();
			pw.ds << msg_id;
			pw.ds << peer_id;
			pw.ds << pa->name;
			pw.ds << ip;
			pw.ds << port;
			pw.ds << guid64;
			pw.ds << midnight_time;
			if (!send_data(pw.buf_out.data(), NP_HIGH, NR_RELIABLE, 0, packet->systemAddress))
				return false;
		}		
		else
			//qWarning() << "[NetPeerData::_send_peer_names] no system address for peer " + it.key();
			qWarning() << "[NetPeerData::_send_peer_names] no yet registred peer " + qNum(peer_id);
	}
	return true;
}

bool NetPeerData::_on_new_peer(Packet *packet, NetPeerHandler *handler)
{
	//decode packet: msg_id, peer_id, peer_name, peer_ip, peer_port, peer_guid64
	PacketReader pr(packet);
	MessageID msg_id;
	int peer_id;
	QString peer_name;
	QByteArray peer_ip;
	int peer_port;
	quint64 peer_guid64;
	int midnight_time;
	pr.ds >> msg_id;
	pr.ds >> peer_id;
	pr.ds >> peer_name;
	pr.ds >> peer_ip;
	pr.ds >> peer_port;
	pr.ds >> peer_guid64;
	pr.ds >> midnight_time;	
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_on_new_peer", "datastream error");
	//synchronise time
	_update_midnight_time(midnight_time);
	//register peer
	NetPeerAddress *pa = _get_peer_address(peer_id);
	if (pa) { //not valid adress
		qWarning() << "[NetPeerData::_on_new_peer] peer id " + qNum(peer_id) + " already exist";
		return false;
	}
	//pa = new NetPeerAddress(peer_name, _udp->GetSystemAddressFromGuid(guid), RakNetGUID(peer_guid64));
	if (peer_id == 0) {
		Q_ASSERT_X(_master_address != UNASSIGNED_SYSTEM_ADDRESS, "NetPeerData::_on_new_peer", "unassigned system address");
		pa = new NetPeerAddress(peer_name, _master_address, RakNetGUID(peer_guid64));
		pa->connected = true;
	}
	else
		pa = new NetPeerAddress(peer_name, SystemAddress(peer_ip.data(), peer_port), RakNetGUID(peer_guid64));
	_insert_peer_address(peer_id, pa);
	if (_peer_names.value(peer_name, -1) >= 0)
		qWarning() << "[NetPeerData::_on_new_peer] peer_name is already taken by " + qNum(_peer_names[peer_name]);
	_peer_names[peer_name] = peer_id;
#if 1 //def DEBUG_NET_PEER
	qDebug() << "[NetPeerData::_on_new_peer] name " + peer_name + 
		", id " + qNum(peer_id) + 
		", ip " + pa->system_address.ToString() + 
		", guid " + pa->guid.ToString();
#endif
	if (handler)
		handler->new_peer(peer_id, peer_name);
	return true;
}

bool NetPeerData::_broadcast_peer_name(int peer_id)
{
	const NetPeerAddress *peer_address = get_peer_address(peer_id);
	if (!peer_address) {
		qWarning() << "[NetPeerData::_broadcast_new_peer] peer address not found for " + qNum(peer_id);
		return false;
	}	
	//send peer name: msg_id, peer_id, peer_name, peer_ip, peer_port, peer_guid64, midnight_time
	PacketWriter pw;
	const MessageID msg_id = ID_USER_PACKET_ENUM + NM_NEW_PEER;	
	QByteArray peer_ip;
	int peer_port;
	peer_address->get_ip_port(peer_ip, peer_port);	
	quint64 guid64 = peer_address->guid.g;
	const int midnight_time = sys->elapsed_time_since_midnight();
	pw.ds << msg_id;
	pw.ds << peer_id;
	pw.ds << peer_address->name;
	pw.ds << peer_ip;
	pw.ds << peer_port;
	pw.ds << guid64;
	pw.ds << midnight_time;	
	return broadcast_data(pw.buf_out.data(), NP_HIGH, NR_RELIABLE, 0);
}

bool NetPeerData::_on_register_peer(Packet *packet, int peer_id)
{
	NetPeerAddress *pa = _get_peer_address(peer_id);
	if (!pa) { //not valid adress
		qWarning() << "[NetPeerData::_on_register_peer] not valid address for peer id " + qNum(peer_id);
		return false;
	}
	if (!pa->name.isEmpty()) { //incoherence
		qWarning() << "[NetPeerData::_on_register_peer] peer name " + pa->name + " already registred for peer id " + qNum(peer_id);
		return false;
	}
	//decode packet: peer_name
	PacketReader pr(packet);
	MessageID msg_id;
	QString peer_name;
	pr.ds >> msg_id;	
	pr.ds >> peer_name;
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_on_register_peer", "datastream error");
	pa->name = _get_peer_unique_name(peer_name, _peer_unique_index);
	_peer_names.insert(pa->name, peer_id);
#if 1 //def DEBUG_NET_PEER
	qDebug() << "[NetPeerData::_on_register_peer] name " + pa->name + 
		", id " + qNum(peer_id) + 
		", ip " + packet->systemAddress.ToString();
#endif
	return true;
}

int NetPeerData::_find_peer_id(const char *str_guid)
{
	QByteArray guid(str_guid);
	return _peer_ids.value(guid, -1);
}

int NetPeerData::_get_peer_id(const char *str_guid)
{
	QByteArray guid(str_guid);
	int id = _peer_ids.value(guid, -1);
	if (id < 0) {
		id = _peer_ids.size() + 1;
		_peer_ids.insert(guid, id);
#ifdef DEBUG_NET_PEER
		qDebug() << "[NetPeerData::_register_peer] new peer: guid=" + guid + ", id=" + qNum(id);
#endif
	}
	return id;
}

QString NetPeerData::_get_peer_unique_name(QString peer_name, int id)
{
	if (peer_name.isEmpty())
		peer_name = "peer#%1";
	peer_name = peer_name.arg(id, 3, 10, QChar('0'));
	if (_peer_names.value(peer_name, -1) >= 0) //existing peer name: add global unique index
		peer_name += '_' + qNum(_peer_unique_index);
	return peer_name;
}

bool NetPeerData::_on_new_peer_id(Packet *packet, int id)
{
	//peer registration
	if (get_peer_address(id)) {
		qWarning() << "[NetPeerData::_on_new_peer_id] peer id " + qNum(id) + " already registred";
		return false;
	}
	//create address
	NetPeerAddress *pa = new NetPeerAddress("", packet->systemAddress, packet->guid);
	_insert_peer_address(id, pa);
	pa->connected = true;
	const int midnight_time = sys->elapsed_time_since_midnight();
	//send peer id: msg_id, peer_id, midnight_time
	PacketWriter pw;
	pw.ds << (MessageID)(ID_USER_PACKET_ENUM + NM_SET_PEER_ID);
	pw.ds << id;
	pw.ds << midnight_time;
	return send_data(pw.buf_out.data(), NP_HIGH, NR_RELIABLE, 0, packet->systemAddress);
}

bool NetPeerData::broadcast_data(const QByteArray &ba, NetPriority np, NetReliability nr, int channel)
{
	_sended_byte_count += ba.size();
	_sended_packet_count++;
	return _udp->Send(ba, ba.size(), _packet_priority(np), _packet_reliability(nr), channel, UNASSIGNED_SYSTEM_ADDRESS, true);
}

bool NetPeerData::send_data(const QByteArray &ba, NetPriority np, NetReliability nr, int channel, const SystemAddress &sa)
{
#if 0
	_dump_send(ba);
#endif
#ifdef CYMO_NET_PEER_PRIVATE_TCP
	SystemAddress to_sa = sa == UNASSIGNED_SYSTEM_ADDRESS ? _remote_sa : sa;
	_tcp->Send(ba, ba.size(), to_sa, to_sa == UNASSIGNED_SYSTEM_ADDRESS);
	return true;
#else
	Q_ASSERT_X(sa != UNASSIGNED_SYSTEM_ADDRESS, "NetPeerData::send_data", "unassigned address");
	_sended_byte_count += ba.size();
	_sended_packet_count++;
	return _udp->Send(ba, ba.size(), _packet_priority(np), _packet_reliability(nr), channel, sa, false);
#endif
}

PacketPriority NetPeerData::_packet_priority(NetPriority np)
{
	switch(np)
	{
	case NP_HIGH: return HIGH_PRIORITY;
	case NP_MEDIUM: return MEDIUM_PRIORITY;
	case NP_LOW: return LOW_PRIORITY;
	}
	return HIGH_PRIORITY;
}

PacketReliability NetPeerData::_packet_reliability(NetReliability nr)
{
	switch(nr)
	{
	case NR_UNRELIABLE: return UNRELIABLE;
	case NR_UNRELIABLE_SEQUENCED: return UNRELIABLE_SEQUENCED;
	case NR_RELIABLE: return RELIABLE;
	case NR_RELIABLE_ORDERED: return RELIABLE_ORDERED;
	case NR_RELIABLE_SEQUENCED: return RELIABLE_SEQUENCED;
	}
	return RELIABLE_ORDERED;
}

void NetPeerData::_remove_peer_address(int peer_id)
{
	QMutexLocker l(&_mutex_send);
	_peer_addresses.remove(peer_id);
}

void NetPeerData::_insert_peer_address(int peer_id, NetPeerAddress *pa)
{
	QMutexLocker l(&_mutex_send);
	_peer_addresses.insert(peer_id, pa);
	_peer_ids.insert(pa->guid.ToString(), peer_id);
}

NetPeerAddress *NetPeerData::_get_peer_address(int peer_id)
{
	QMutexLocker l(&_mutex_send);
	return _peer_addresses.value(peer_id, NULL);
}

const NetPeerAddress *NetPeerData::get_peer_address(int peer_id) const
{
	QMutexLocker l(&_mutex_send);
	return _peer_addresses.value(peer_id, NULL);
}

int NetPeerData::get_peer_id(const QString &name) const
{
	return _peer_names.value(name, -1);
}

QString NetPeerData::get_stats()
{
	char str[4096];
#ifdef CYMO_NET_PEER_PRIVATE_TCP
	sprintf(str, "TCP stats in progress...");
#else
	//StatisticsToString(_udp->GetStatistics(UNASSIGNED_SYSTEM_ADDRESS), str, 2);
	StatisticsToString(_udp->GetStatistics(UNASSIGNED_SYSTEM_ADDRESS), str, 0);
#endif
	QString qs(str);
	qs += qNum(_peer_addresses.size()) + " registred peers\n";
	qs += "client has " + 
		qNum(NetClientHandleFactory::instance()->get_handle_count()) + " handles, " + 
		qNum(NetClientClassFactory::instance()->get_class_count()) + " classes, " + 
		qNum(NetClientClassFactory::instance()->get_object_count()) + " objects\n";
	qs += "server has " + 
		qNum(NetServerHandleFactory::instance()->get_handle_count()) + " handles, " + 
		qNum(NetServerClassFactory::instance()->get_class_count()) + " classes, " + 
		qNum(NetServerClassFactory::instance()->get_object_count()) + " objects\n";
	const int cur_time = sys->elapsed_time();
	int kbs = 0;
	if (cur_time - _last_sended_time > 0)
		kbs = ((_sended_byte_count - _last_sended_byte_count) * 1000 / (cur_time - _last_sended_time)) >> 7;
	_last_sended_byte_count = _sended_byte_count;
	_last_sended_time = cur_time;
	qs += "peer sended: " + qNum(_sended_packet_count) + " (" + qNum(_sended_byte_count) + " b) " + qNum(kbs) + " kbs\n";
	QString recept_by_msg_id;
	int received_packet_count = 0, received_byte_count = 0;
	recept_by_msg_id += "peer received: ";
	int msd_id_by_line = 0;
	for (int i = 0; i < 256; i++) {
		received_packet_count += _received_packet_count_by_id[i];
		received_byte_count += _received_byte_count_by_id[i];
		if (_received_packet_count_by_id[i] || _received_byte_count_by_id[i]) {
			if (msd_id_by_line)
				recept_by_msg_id += ", ";
			recept_by_msg_id += "#" + qNum(i) + " " + qNum(_received_packet_count_by_id[i]) + " (" + qNum(_received_byte_count_by_id[i]) + " b)";
			msd_id_by_line = (msd_id_by_line + 1) % 4;
			if (msd_id_by_line == 0)
				recept_by_msg_id += "\npeer received: ";
		}
	}
	if (received_packet_count || received_byte_count)
		qs += recept_by_msg_id + "\n";
	qs += "peer total received: " + qNum(received_packet_count) + " (" + qNum(received_byte_count) + " b)\n";
	//_reset_stats();
	return qs;
}

void NetPeerData::msleep(int ms)
{
	RakSleep(ms);
}

bool NetPeerData::ping()
{
	if (_master_address == UNASSIGNED_SYSTEM_ADDRESS)
		return false;
	//encode packet: msg_id, ping_id, time
	PacketWriter pw;
	const MessageID msg_id = ID_USER_PACKET_ENUM + NM_PING;
	Time64 ping_time = sys->current_time();
	pw.ds << msg_id;
	pw.ds << _ping_count;
	pw.ds << ping_time;
	_ping_count++;
	return send_data(pw.buf_out.data(), NP_HIGH, NR_RELIABLE, 0, _master_address);
}

bool NetPeerData::_on_ping(Packet *packet)
{
	//decode packet: msg_id, ping_id, time
	PacketReader pr(packet);
	MessageID msg_id;
	int ping_id;
	Time64 time;
	pr.ds >> msg_id;
	pr.ds >> ping_id;
	pr.ds >> time;
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_on_ping", "datastream error");
	//encode packet: msg_id, ping_id, time, midnight_time
	PacketWriter pw;
	msg_id = ID_USER_PACKET_ENUM + NM_PONG;
	const int midnight_time = sys->elapsed_time_since_midnight();
	pw.ds << msg_id;
	pw.ds << ping_id;
	pw.ds << time;
	pw.ds << midnight_time;
	return send_data(pw.buf_out.data(), NP_HIGH, NR_RELIABLE, 0, packet->systemAddress);
}

bool NetPeerData::_on_pong(Packet *packet)
{
	//decode packet: msg_id, ping_id, time, midnight_time
	PacketReader pr(packet);
	MessageID msg_id;
	int ping_id;
	Time64 ping_time;
	int midnight_time;
	pr.ds >> msg_id;
	pr.ds >> ping_id;
	pr.ds >> ping_time;
	pr.ds >> midnight_time;
	Q_ASSERT_X(pr.ds.status() == QDataStream::Ok, "NetPeerData::_on_pong", "datastream error");
	_update_midnight_time(midnight_time);
	//compare time
	const int elapsed_time = sys->current_time() - ping_time;
	qDebug() << "NetPeerData: Ping #" + qNum(ping_id) + " in " + qNum(elapsed_time) + " ms";
	return true;
}

void NetPeerData::_reset_stats()
{
	_sended_byte_count = 0;
	_sended_packet_count = 0;
	_last_sended_byte_count = 0;
	_last_sended_time = sys->elapsed_time();
	for (int i = 0; i < 256; i++) {
		_received_byte_count_by_id[i] = 0;
		_received_packet_count_by_id[i] = 0;
	}
}

//NetPeer

template<>
NetPeer *Singleton<NetPeer>::_instance = NULL;

NetPeer::NetPeer() :
_d(new NetPeerData)
{
}

NetPeer::~NetPeer()
{
	delete _d;
}

bool NetPeer::connect(int peer_id)
{
	const NetPeerAddress *pa = _d->get_peer_address(peer_id);
	if (pa) {
		QByteArray ip;
		int port;
		pa->get_ip_port(ip, port);
		return _d->connect(ip, port);
	}
	return false;
}

bool NetPeer::connect(const QString &server_ip, int server_port)
{
	return _d->connect(server_ip, server_port);
}

int NetPeer::process(NetPeerHandler *handler, int max_time)
{
	return _d->process(handler, max_time);
}

bool NetPeer::send_data(const QByteArray &ba, NetPriority np, NetReliability nr, int channel, int peer_id)
{
	const NetPeerAddress *pa = _d->get_peer_address(peer_id);
	if (pa && pa->connected)		
		return _d->send_data(ba, np, nr, channel, pa->system_address);
	return false;
}

void NetPeer::msleep(int ms)
{
	_d->msleep(ms);
}

bool NetPeer::shutdown()
{
	return _d->shutdown();
}

bool NetPeer::startup(int server_port, int max_connexions, int max_clients, bool master)
{
	return _d->startup(server_port, max_connexions, max_clients, master);
}

bool NetPeer::send_create_object(const NetHandle *handle, const QString &ressource_name)
{
	const NetPeerAddress *pa = _d->get_peer_address(handle->host_id());
	if (pa && pa->connected)		
		return _d->send_create_object(handle->handle_id(), ressource_name, handle->channel(), pa->system_address);
	return false;
}

bool NetPeer::send_destroy_object(const NetHandle *handle)
{
	const NetPeerAddress *pa = _d->get_peer_address(handle->host_id());
	if (pa && pa->connected)
		return _d->send_destroy_object(handle->handle_id(), handle->channel(), pa->system_address);
	return false;
}

QString NetPeer::get_stats()
{
	return _d->get_stats();
}

bool NetPeer::broadcast_data(const QByteArray &ba, NetPriority np, NetReliability nr, int channel)
{
	return _d->broadcast_data(ba, np, nr, channel);
}

int NetPeer::get_peer_id(const QString &name) const
{
	if (name.isEmpty())
		return _d->peer_id;
	return _d->get_peer_id(name);
}

QString NetPeer::get_peer_name(int peer_id) const
{
	if (peer_id < 0)
		peer_id = _d->peer_id;
	const NetPeerAddress *pa = _d->get_peer_address(peer_id);
	if (pa)
		return pa->name;
	return "";
}

bool NetPeer::register_peer(const QString &name)
{
	return _d->register_peer(name);
}

int NetPeer::get_lowest_ping()
{
	return _d->lowest_ping();
}

int NetPeer::midnight_time() const
{
	return _d->midnight_time();
}

bool NetPeer::has_log() const
{
	return _d->has_log();
}

void NetPeer::log(const KeyValueList &params)
{
	_d->log(params);
}