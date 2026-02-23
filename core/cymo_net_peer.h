//Gilles Cadet (September 2009)

#ifndef CYMO_NET_PEER_H
#define CYMO_NET_PEER_H

#include "cymo_core.h"
#include "cymo_singleton.h"
#include "cymo_net_handle_id.h"
#include "cymo_net_priority.h"
#include "cymo_net_reliability.h"
#include "cymo_time64.h"

namespace CYMO
{
	
	class KeyValueList;
	class NetHandle;
	class NetPeerData;
	class NetPeerHandler;

	//NetPeer
	class CYMO_CORE_API NetPeer : public Singleton<NetPeer>
	{
	public:
		bool broadcast_data(const QByteArray &ba, NetPriority np, NetReliability nr, int channel);
		bool connect(int peer_id);
		bool connect(const QString &server_ip, int server_port);
		int get_lowest_ping();
		int get_peer_id(const QString &name = "") const;
		QString get_peer_name(int peer_id = -1) const;
		QString get_stats();
		bool has_log() const;
		void log(const KeyValueList &params);
		int midnight_time() const;
		void msleep(int ms);
		int process(NetPeerHandler *handler = NULL, int max_time = 5);
		bool register_peer(const QString &name = "");		
		bool send_create_object(const NetHandle *handle, const QString &ressource_name);
		bool send_destroy_object(const NetHandle *handle);
		bool send_data(const QByteArray &ba, NetPriority np, NetReliability nr, int channel, int peer_id);		
		bool shutdown();
		bool startup(int server_port = 0, int max_connexions = 1, int max_clients = 0, bool master = false);				

	private:		
		NetPeer();
		virtual ~NetPeer();

	private:
		NetPeerData *_d;

		friend class Singleton<NetPeer>;
	};

}

#endif //CYMO_NET_PEER_H