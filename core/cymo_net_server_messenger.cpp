//Gilles Cadet (November 2009)

#include "cymo_net_server_messenger.h"

#include "cymo_net_group.h"
#include "cymo_net_group_manager.h"
#include "cymo_net_handle.h"
#include "cymo_net_message.h"

#include <QtDebug>

//#define DEBUG_CYMO_NET_SERVER_MESSENGER_H

namespace CYMO
{

	//Chatter
	class NetChatter
	{
	public:	
		NetChatter(NetHandle *handle) : _handle(handle), _voice_channel_opened(false)
		{
		}

	public:
		NetHandle *handle() { return _handle; }
		void open_voice_channel(const QString &audio_codec, const QByteArray &audio_params)
		{
			_audio_codec = audio_codec.toAscii();
			_audio_params = audio_params;
			_checksum = (qChecksum(_audio_codec.data(), _audio_codec.size()) << 16) | qChecksum(_audio_params.data(), _audio_params.size());
			_voice_channel_opened = true;
		}
		void close_voice_channel()
		{
			_voice_channel_opened = false;
		}
		bool is_voice_channel_opened() const 
		{ 
			return _voice_channel_opened; 
		}
		bool is_voice_compatible(const NetChatter *other) const 
		{
			return _checksum == other->_checksum;
		}

	private:
		NetHandle *_handle;
		QByteArray _audio_codec;
		QByteArray _audio_params;
		bool _voice_channel_opened;
		unsigned int _checksum;
	};


}

using namespace CYMO;

//NetServerMessenger

NetServerMessenger::NetServerMessenger(const QString &name) : NetObject(name),
_group_manager(NULL)
{
}

NetServerMessenger::~NetServerMessenger()
{
	QList<NetChatter *> all_chatters = _chatters.values();
	for (int i = 0; i < all_chatters.size(); i++)
		delete all_chatters[i];
}

int NetServerMessenger::send_text(NetMessage *message, QString text, NetGroupID to_group_id)
{
	const NetMsnPeerID from_peer_id = message->sender->handle_id().peer_id();
	NetChatter *from_chatter = _chatters.value(from_peer_id, NULL);
	if (!from_chatter) {
		qWarning() << "[NetServerMessenger::send_text]: no chatter stored for FROM peer id " + qNum(from_peer_id);
		return -1;
	}
	QList<int> to_peer_ids;
	_fill_peer_ids(to_group_id, to_peer_ids);
	for (int i = 0; i < to_peer_ids.size(); i++) {
		const int receiver_peer_id = to_peer_ids[i];
		NetChatter *to_chatter = _chatters.value(receiver_peer_id, NULL);
		if (!to_chatter) {
			qWarning() << "[NetServerMessenger::send_text]: no chatter stored for TO peer id " + qNum(receiver_peer_id);
			return -1;
		}
		to_chatter->handle()->call("on_recv_text", text, from_peer_id);
	}	
	return 0;
}

int NetServerMessenger::close_voice_channel(NetMessage *message)
{
	const int peer_id = message->sender->handle_id().peer_id();
	NetChatter *chatter = _chatters.value(peer_id, NULL);
	if (!chatter) {
		qWarning() << "[NetServerMessenger::close_voice_channel]: no chatter stored for peer id " + qNum(peer_id);
		return -1;
	}
	chatter->close_voice_channel();
#if defined(DEBUG_CYMO_NET_SERVER_MESSENGER_H)
	qDebug() << "[NetServerMessenger::close_voice_channel] peer_id " + qNum(peer_id);
#endif
	return 0;
}

int NetServerMessenger::open_voice_channel(NetMessage *message, QString codec_name, QByteArray params)
{
	const int peer_id = message->sender->handle_id().peer_id();
	NetChatter *chatter = _chatters.value(peer_id, NULL);
	if (!chatter) {
		qWarning() << "[NetServerMessenger::open_voice_channel]: no chatter stored for peer id " + qNum(peer_id);
		return -1;
	}
	chatter->open_voice_channel(codec_name, params);
#if defined(DEBUG_CYMO_NET_SERVER_MESSENGER_H)
	qDebug() << "[NetServerMessenger::open_voice_channel] codec " + codec_name + ", params " + params + ", peer_id " + qNum(peer_id);
#endif
	return 0;
}

void NetServerMessenger::_fill_peer_ids(NetGroupID group_id, QList<int> &peer_ids)
{
	if (group_id.type() == NetGroupID::NO_TYPE) { //one peer or all peers
		const NetMsnPeerID peer_id = group_id.peer_id();				
		if (peer_id == 0) //broadcast
			peer_ids = _chatters.keys();
		else //unicast
			peer_ids.append(peer_id);
	}
	else { //group peers
		NetGroup *group = _group_manager->get_group(group_id);
		if (group) {
			NetGroup::Iterator it = group->get_peer_iterator();
			while (it.has_next())
				peer_ids.append(group->get_next_peer(it));
		}
	}	
}

int NetServerMessenger::send_voice(NetMessage *message, QByteArray coded_sound, NetMsnTalkID talk_id, NetMsnTimestamp timestamp, NetGroupID to_group_id)
{
	const NetMsnPeerID from_peer_id = message->sender->handle_id().peer_id();		
	NetChatter *from_chatter = _chatters.value(from_peer_id, NULL);
	if (!from_chatter) {
		qWarning() << "[NetServerMessenger::send_voice]: no chatter stored for FROM peer id " + qNum(from_peer_id);
		return -1;
	}
	if (!from_chatter->is_voice_channel_opened()) {
		qWarning() << "[NetServerMessenger::send_voice]: no voice channel for FROM peer id " + qNum(from_peer_id);
		return -1;
	}
	QList<int> to_peer_ids;
	_fill_peer_ids(to_group_id, to_peer_ids);
	for (int i = 0; i < to_peer_ids.size(); i++) {
		const int receiver_peer_id = to_peer_ids[i];
		if (receiver_peer_id != from_peer_id) {
			NetChatter *to_chatter = _chatters.value(receiver_peer_id, NULL);
			if (!to_chatter) {
				qWarning() << "[NetServerMessenger::send_voice]: no chatter stored for TO peer id " + qNum(receiver_peer_id);
				return -1;
			}
			if (!to_chatter->is_voice_channel_opened()) {
				qWarning() << "[NetServerMessenger::send_voice]: no voice channel for TO peer id " + qNum(receiver_peer_id);
				return -1;
			}
			if (!from_chatter->is_voice_compatible(to_chatter)) {
				qWarning() << "[NetServerMessenger::send_voice]: voice incompatibility between FROM peer id " + qNum(from_peer_id) + 
					" and TO peer id" + qNum(receiver_peer_id);
				return -1;
			}
			//send to receiver	
			to_chatter->handle()->call("on_recv_voice", coded_sound, talk_id, timestamp, from_peer_id);
		}
	}	
	return 0;
}

void NetServerMessenger::on_attach(NetHandle *nh)
{
	if (!_group_manager)
		_group_manager = NetGroupManager::instance();
	const int peer_id = nh->handle_id().peer_id();
	NetChatter *chatter = _chatters.value(peer_id, NULL);
	if (!chatter) {
		_chatters.insert(peer_id, new NetChatter(nh));
#ifdef DEBUG_CYMO_NET_SERVER_MESSENGER_H
		qWarning() << "[NetServerMessenger::on_attach]: new handle index " + qNum(nh->handle_id().index()) + 
			", peer_id " + qNum(nh->handle_id().peer_id());
#endif
	}
	else if (chatter->handle()->handle_id().peer_id() != nh->handle_id().peer_id()) {
		qWarning() << "[NetServerMessenger::on_attach]: bad handle stored for peer id " + qNum(peer_id);
		qWarning() << "[NetServerMessenger::on_attach]: stored handle index " + qNum(chatter->handle()->handle_id().index()) + 
			", peer_id " + qNum(chatter->handle()->handle_id().peer_id());
		qWarning() << "[NetServerMessenger::on_attach]: attach handle index " + qNum(nh->handle_id().index()) + 
			", peer_id " + qNum(nh->handle_id().peer_id());
	}
}

void NetServerMessenger::on_detach(NetHandle *nh)
{
	const int peer_id = nh->handle_id().peer_id();
	NetChatter *chatter = _chatters.take(peer_id);
	if (chatter)
		delete chatter;
	else
		qWarning() << "[NetServerMessenger::on_detach]: no chatter stored for peer id " + qNum(peer_id);
}