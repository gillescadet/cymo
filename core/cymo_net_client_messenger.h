//Gilles Cadet (November 2009)

#ifndef CYMO_NET_CLIENT_MESSENGER_H
#define CYMO_NET_CLIENT_MESSENGER_H

#include "cymo_core.h"

#include "cymo_event.h"
#include "cymo_net_group_id.h"
#include "cymo_net_messenger.h"
#include "cymo_net_object.h"

namespace CYMO
{

	class MediaCompressedSound;
	class NetMessage;
	class EventManager;

	//NetClientMessenger
	class CYMO_CORE_API NetClientMessenger : public NetObject
	{
	public:
		NetClientMessenger(const QString &name);
		virtual ~NetClientMessenger();

	public:
		bool close_voice_channel();
		bool is_voice_channel_opened() const { return _voice_channel_opened; }
		bool open_voice_channel(const QString &codec_name, const KeyValueList &params);		
		bool send_text(const QString &text, NetGroupID to_group_id);
		bool send_voice(QByteArray coded_sound, NetMsnTalkID talk_id, NetMsnTimestamp timestamp, NetGroupID to_group_id);

	public:
		int get_voice_recv_byte_count() const { return _voice_recv_byte_count; }
		float get_voice_recv_kbs();
		int get_voice_send_byte_count() const { return _voice_send_byte_count; }
		float get_voice_send_kbs();
		
	public: //slots
		int on_recv_text(NetMessage *message, QString text, NetMsnPeerID from_peer_id);
		int on_recv_voice(NetMessage *message, QByteArray coded_sound, NetMsnTalkID talk_id, NetMsnTimestamp timestamp, NetMsnPeerID from_peer_id);

	private:
		void _clear_stats();
		void _update_recv_kbs();
		void _update_send_kbs();

	private:
		EventManager *_event_manager;
		EventType _event_type_chat;
		EventType _event_type_talk;
		bool _voice_channel_opened;
		int _voice_send_byte_count;
		int _voice_send_byte_count_by_second;
		Time64 _voice_send_last_time;
		float _voice_send_kbs;
		int _voice_recv_byte_count;
		int _voice_recv_byte_count_by_second;
		Time64 _voice_recv_last_time;
		float _voice_recv_kbs;

	};

}

#endif //CYMO_NET_CLIENT_MESSENGER_H