//Gilles Cadet (September 2009)

#ifndef CYMO_NET_PEER_PRIVATE_H
#define CYMO_NET_PEER_PRIVATE_H

#include "cymo_core.h"
#include "cymo_net_priority.h"
#include "cymo_net_reliability.h"

//#define CYMO_NET_PEER_PRIVATE_TCP

#ifdef CYMO_NET_PEER_PRIVATE_TCP

#include "PacketizedTCP.h"

#else

#include "RakPeerInterface.h"
#include "TCPInterface.h"
#include "HTTPConnection.h"

#endif

#include <QHash>
#include <QMap>
#include <QMutex>
#include <QQueue>
#include <QString>
#include <QStringList>

class QByteArray;

class RakPeerInterface;
class HttpConnection;
class TCPInterface;
class Packet;
struct SystemAddress;

namespace CYMO
{

	class KeyValueList;

	//NetPeerAddress
	struct NetPeerAddress
	{		
	public:
		NetPeerAddress(const QString &aname, const SystemAddress &asystem_address, const RakNetGUID &aguid) : name(aname), system_address(asystem_address), guid(aguid), connected(false)
		{
		}
	public:
		QString name;
		SystemAddress system_address;
		const RakNetGUID guid;
		bool connected;
		bool get_ip_port(QByteArray &ip, int &port) const
		{
			ip = "127.0.0.1";
			port = 0;
			const QStringList ip_port = QString(system_address.ToString()).split(':');
			if (ip_port.size() != 2)
				return false;
			ip = QByteArray(ip_port[0].toAscii());
			port = ip_port[1].toInt();
			return true;
		}
	};

	//NetPeerData
	class NetPeerData
	{
	public:
		NetPeerData();
		virtual ~NetPeerData();

	public:		
		bool broadcast_data(const QByteArray &ba, NetPriority np, NetReliability nr, int channel);
		bool connect(const QString &server_ip, int server_port);		
		const NetPeerAddress *get_peer_address(int peer_id) const;
		int get_peer_id(const QString &name) const;
		QString get_stats();
		bool has_log()  const { return _http_log; }
		void log(const KeyValueList &params);
		int lowest_ping();
		int midnight_time() const;
		bool ping();
		int process(NetPeerHandler *handler, int max_time);
		bool register_peer(const QString &name);
		bool send_create_object(NetHandleID handle_id, const QString &ressource_name, int channel, const SystemAddress &sa);
		bool send_destroy_object(NetHandleID handle_id, int channel, const SystemAddress &sa);
		bool send_data(const QByteArray &ba, NetPriority np, NetReliability nr, int channel, const SystemAddress &sa);		
		void msleep(int ms);
		bool shutdown();
		bool startup(int server_port, int max_connexions, int max_clients, bool master, QString server_ip = "");		

	public:
		bool started;
		int peer_id;

	private:
		bool _broadcast_peer_name(int peer_id);
		bool _check_peer_registration(int peer_id, const Packet *packet);
		bool _connect_to_log(const QByteArray &host_name);
		int _find_peer_id(const char *str_guid);
		int _get_peer_id(const char *str_guid);
		NetPeerAddress *_get_peer_address(int peer_id);
		QString _get_peer_unique_name(QString peer_name, int id);
		void _insert_peer_address(int peer_id, NetPeerAddress *pa);
		PacketPriority _packet_priority(NetPriority np);
		PacketReliability _packet_reliability(NetReliability nr);
		void _process_log(int max_time);
		bool _on_connect_peer(Packet *packet, int peer_id);
		bool _on_create_object(Packet *packet);
		bool _on_delete_peer(Packet *packet, NetPeerHandler *handler);
		bool _on_destroy_object(Packet *packet);
		bool _on_lost_connection(int remote_peer_id);
		bool _on_new_peer_id(Packet *packet, int id);
		bool _on_new_peer(Packet *packet, NetPeerHandler *handler);
		bool _on_ping(Packet *packet);
		bool _on_pong(Packet *packet);
		bool _on_register_peer(Packet *packet, int peer_id);
		bool _on_rpc_call(Packet *packet, Time64 time);
		int _on_rpc_reply(Packet *packet);		
		bool _on_set_handle_handle_id(Packet *packet);
		bool _on_set_peer_id(Packet *packet);
		Time64 _read_packet_time(Packet *packet);
		void _remove_peer_address(int peer_id);
		void _reset_stats();
		bool _send_peer_names(Packet *packet);
		void _update_midnight_time(int remote_midnight_time);

	private:
#if defined(CYMO_NET_PEER_PRIVATE_TCP)
		PacketizedTCP *_tcp;
		SystemAddress _remote_sa;
		int _overflow_checked_time;
		bool _overflow_detected;
#else
		RakPeerInterface *_udp;
#endif
		TCPInterface *_tcp_log;
		HTTPConnection *_http_log;
		QQueue<KeyValueList> _logs;
		QHash<QByteArray, int> _peer_ids;
		//QHash<int, NetPeerAddress *> _peer_addresses;
		QMap<int, NetPeerAddress *> _peer_addresses; //need to be sorted by peer_id
		QHash<QString, int> _peer_names;
		int _ping_count;
		SystemAddress _master_address;
		mutable QMutex _mutex_send;
		int _received_byte_count_by_id[256];
		int _received_packet_count_by_id[256];
		int _sended_byte_count;
		int _last_sended_byte_count;
		int _last_sended_time;
		int _sended_packet_count;
		int _midnight_time_offset;
		int _peer_unique_index;
		QString _log_id;
		int _last_log_time;
		int _last_process_log_time;
		QMutex _mutex_log;
	};

}

#endif //CYMO_NET_PEER_PRIVATE_H