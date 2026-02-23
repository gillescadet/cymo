//Gilles Cadet (September 2009)

#ifndef CYMO_NET_CLIENT_DATA_TRANSFER_H
#define CYMO_NET_CLIENT_DATA_TRANSFER_H

#include "cymo_core.h"
#include "cymo_net_object.h"

#include <QTime>
#include <QVector>

namespace CYMO
{

	class NetHandle;
	class NetMessage;

	//NetClientDataTime
	struct CYMO_CORE_API NetClientDataTime
	{
		NetClientDataTime() {}
		NetClientDataTime(int aelapsed_time, int abyte_received) : elapsed_time(aelapsed_time), byte_received(abyte_received)
		{
		}
		int elapsed_time;
		int byte_received;
	};

	//NetClientDataTransfer
	class CYMO_CORE_API NetClientDataTransfer : public NetObject
	{
	public:
		NetClientDataTransfer(const QString &name);
		virtual ~NetClientDataTransfer();

	public:
		const unsigned char *buffer() const { return _buffer; }
		int byte_received() const { return _byte_received; }
		int byte_remaining() const { return _byte_remaining; }
		int elapsed_time() const;
		bool finished() const { return byte_received() && !byte_remaining(); }
		void get();
		void pause();
		void save_stats(const QString &file_name);

	public: //slot
		int on_new_block(NetMessage *message, QByteArray data, int remaining_size);

	private:
		void _update_server(NetHandle *nh);

	private:
		unsigned char *_buffer;
		int _byte_received;
		int _byte_received_sended;
		int _byte_remaining;
		QTime _time;
		bool _running;
		QVector<NetClientDataTime> data_times;
	};

}

#endif //CYMO_NET_CLIENT_DATA_TRANSFER_H