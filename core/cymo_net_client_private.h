//Gilles Cadet (August 2009)

#ifndef CYMO_NET_CLIENT_PRIVATE_H
#define CYMO_NET_CLIENT_PRIVATE_H

#include "cymo_core.h"

#include <QString>

class Packet;
class RakPeerInterface;

namespace CYMO
{

	//NetClientData
	class NetClientData
	{
	public:
		NetClientData();
		virtual ~NetClientData();

	public:
		bool connect(const QString &server_ip, int server_port);
		int process(int max_time);
		bool send_data(const QByteArray &ba);

	public:
		bool is_connected;

	private:
		int _on_rpc_reply(Packet *packet);
		void _on_set_handle_net_id(Packet *packet);

	private:
		RakPeerInterface *_peer;
		QString _server_ip;
		int _server_port;
	};

}

#endif //CYMO_NET_CLIENT_PRIVATE_H
