//Gilles Cadet (November 2009)

#ifndef CYMO_NET_SERVER_MESSENGER_H
#define CYMO_NET_SERVER_MESSENGER_H

#include "cymo_core.h"

#include "cymo_net_group_id.h"
#include "cymo_net_messenger.h"
#include "cymo_net_object.h"

#include <QHash>

namespace CYMO
{

	class NetChatter;
	class NetGroupManager;
	class NetMessage;

	//NetServerMessenger
	class CYMO_CORE_API NetServerMessenger : public NetObject
	{
	public:
		NetServerMessenger(const QString &name);
		virtual ~NetServerMessenger();

	public: //slots
		int close_voice_channel(NetMessage *message);
		int open_voice_channel(NetMessage *message, QString codec_name, QByteArray params);
		int send_text(NetMessage *message, QString text, NetGroupID to_group_id);
		int send_voice(NetMessage *message, QByteArray coded_sound, NetMsnTalkID talk_id, NetMsnTimestamp timestamp, NetGroupID to_group_id);

	protected: //overriden from NetObject
		void on_attach(NetHandle *nh);
		void on_detach(NetHandle *nh);

	private:
		void _fill_peer_ids(NetGroupID group_id, QList<int> &peer_ids);

	private:
		QHash<int, NetChatter *> _chatters;
		NetGroupManager *_group_manager;
	};

}

#endif //CYMO_NET_SERVER_MESSENGER_H