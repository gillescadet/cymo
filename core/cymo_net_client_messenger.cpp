//Gilles Cadet (November 2009)

#include "cymo_net_client_messenger.h"

#include "cymo_event_manager.h"
#include "cymo_net_handle.h"
#include "cymo_net_message.h"
#include "cymo_system.h"

#include <QtDebug>

//#define DEBUG_CYMO_NET_CLIENT_MESSENGER_H

using namespace CYMO;

//NetClientMessenger

NetClientMessenger::NetClientMessenger(const QString &name) : NetObject(name),
_event_manager(EventManager::instance()),
_voice_channel_opened(false)
{
	_event_type_chat = _event_manager->register_type("chat");
	_event_type_talk = _event_manager->register_type("talk");
	_clear_stats();
}

NetClientMessenger::~NetClientMessenger()
{
}

void NetClientMessenger::_clear_stats()
{
	_voice_send_byte_count = 0;
	_voice_send_byte_count_by_second = 0;
	_voice_send_last_time = sys->current_time();
	_voice_send_kbs = 0;
	_voice_recv_byte_count = 0;
	_voice_recv_byte_count_by_second = 0;
	_voice_recv_last_time = sys->current_time();
	_voice_recv_kbs = 0;
}

bool NetClientMessenger::send_text(const QString &text, NetGroupID to_group_id)
{
#if defined(DEBUG_CYMO_NET_CLIENT_MESSENGER_H)
	qDebug() << "[NetClientMessenger::send_text] send " + text + " to " + qNum(to_peer_id);
#endif
	KeyValueList params;
	params.insert("action", "send_text");
	params.insert("text", text);
	NetPeer::instance()->log(params);
	return get_main_handle()->call("send_text", text, to_group_id);
}

bool NetClientMessenger::close_voice_channel()
{
	if (!_voice_channel_opened)
		return false;
#if defined(DEBUG_CYMO_NET_CLIENT_MESSENGER_H)
	qDebug() << "[NetClientMessenger::close_voice_channel]";
#endif
	_voice_channel_opened = !get_main_handle()->call("close_voice_channel");
	return !_voice_channel_opened;
}

bool NetClientMessenger::open_voice_channel(const QString &codec_name, const KeyValueList &params)
{
	if (_voice_channel_opened)
		return false;
	QByteArray string_params = params.to_string();
#if defined(DEBUG_CYMO_NET_CLIENT_MESSENGER_H)
	qDebug() << "[NetClientMessenger::open_voice_channel] coded " + codec_name + " params " + string_params;
#endif
	_voice_channel_opened = get_main_handle()->call("open_voice_channel", codec_name, string_params);
	_clear_stats();
	return _voice_channel_opened;
}

void NetClientMessenger::_update_recv_kbs()
{
	const Time64 cur_time = sys->current_time();
	if (cur_time - _voice_recv_last_time > 500) {
		_voice_recv_kbs = (float)_voice_recv_byte_count_by_second * 1000 * 8 / 1024 / (cur_time - _voice_recv_last_time);
		_voice_recv_byte_count_by_second = 0;
		_voice_recv_last_time = cur_time;
	}
}

void NetClientMessenger::_update_send_kbs()
{
	const Time64 cur_time = sys->current_time();
	if (cur_time - _voice_send_last_time > 500) {
		_voice_send_kbs = (float)_voice_send_byte_count_by_second * 1000 * 8 / 1024 / (cur_time - _voice_send_last_time);
		_voice_send_byte_count_by_second = 0;
		_voice_send_last_time = cur_time;
	}
}

float NetClientMessenger::get_voice_recv_kbs()
{
	_update_recv_kbs();
	return _voice_recv_kbs;
}

float NetClientMessenger::get_voice_send_kbs()
{
	_update_send_kbs();
	return _voice_send_kbs;
}

bool NetClientMessenger::send_voice(QByteArray coded_sound, NetMsnTalkID talk_id, NetMsnTimestamp timestamp, NetGroupID to_group_id)
{
	if (!_voice_channel_opened)
		return false;
	//update stats
	_voice_send_byte_count += coded_sound.size();
	_voice_send_byte_count_by_second += coded_sound.size();
	_update_send_kbs();
	//send
	return get_main_handle()->call("send_voice", coded_sound, talk_id, timestamp, to_group_id);
}

int NetClientMessenger::on_recv_text(NetMessage *message, QString text, NetMsnPeerID from_peer_id)
{
	KeyValueList keys;
	keys.insert("text", text);
	keys.insert("from_peer_id", qNum(from_peer_id));	
	_event_manager->enqueue_event(_event_manager->create_event(_event_type_chat, keys));
#if defined(DEBUG_CYMO_NET_CLIENT_MESSENGER_H)
	qDebug() << "[NetClientMessenger::on_recv_text] receive " + text + " from " + qNum(from_peer_id);
#endif
	return 0;
}

int NetClientMessenger::on_recv_voice(NetMessage *message, QByteArray coded_sound, NetMsnTalkID talk_id, NetMsnTimestamp timestamp, NetMsnPeerID from_peer_id)
{
	//update stats
	_voice_recv_byte_count += coded_sound.size();
	_voice_recv_byte_count_by_second += coded_sound.size();
	_update_recv_kbs();
	//recv
	KeyValueList keys;
	keys.insert("talk_id", qNum(talk_id));
	keys.insert("timestamp", qNum(timestamp));
	keys.insert("from_peer_id", qNum(from_peer_id));	
	_event_manager->enqueue_event(_event_manager->create_event(_event_type_talk, keys, message->send_time, coded_sound));
	return 0;
}