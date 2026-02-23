//Gilles Cadet (November 2009)

#ifndef CYMO_NET_PEER_HANDLER_H
#define CYMO_NET_PEER_HANDLER_H

namespace CYMO
{

	//NetPeerHandler
	class NetPeerHandler
	{
	public:
		virtual void connection_attempt_failed() = 0;
		virtual void connection_request_accepted(bool is_master, int id, const QString &name) = 0;	
		virtual void connection_accepted()= 0;
		virtual void connection_lost(int remote_peer_id) = 0;
		virtual void delete_peer(int id, const QString &name) = 0;
		virtual void diconnection_notification() = 0;
		virtual void new_incoming_connection(int remote_peer_id, const QString &name) = 0;
		virtual void new_peer(int id, const QString &name) = 0;
		virtual void register_peer(int remote_peer_id) = 0;
	};

}

#endif //CYMO_NET_PEER_HANDLER_H