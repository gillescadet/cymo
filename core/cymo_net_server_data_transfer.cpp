//Gilles Cadet (September 2009)

#include "cymo_net_server_data_transfer.h"
#include "cymo_file_stream.h"
#include "cymo_net_handle.h"
#include "cymo_net_message.h"

#include <QtDebug>

//#define DEBUG_NET_SERVER_DATA_TRANSFER

using namespace CYMO;

class NetHandleData
{
public:
	NetHandleData() : pos(0)
	{
	}

public:
	int pos;
};

//NetServerDataTransfer

NetServerDataTransfer::NetServerDataTransfer(const QString &name) : NetObject(name),
_stream(new FileStream(name)),
_file_size(-1),
_buffer(new char[BLOCK_SIZE])
{
}

NetServerDataTransfer::~NetServerDataTransfer()
{
	delete _stream;
}

int NetServerDataTransfer::_send_data(NetHandle *nh)
{
	NetHandleData *d = nh->data<NetHandleData>();
	_stream->seek(d->pos);
	int byte_count = 0;
	while (byte_count < SEND_SIZE) {		
		const int byte_read = _stream->read(_buffer, BLOCK_SIZE);		
		if (byte_read) {			
			QByteArray ba(_buffer, byte_read);
			d->pos += byte_read;
			nh->call("on_new_block", ba, _file_size - d->pos);
#ifdef DEBUG_NET_SERVER_DATA_TRANSFER
			qDebug() << "[NetServerDataTransfer::_send_data] (peer " + 
				qNum(nh->handle_id().peer_id()) + ", index " + qNum(nh->handle_id().index()) + 
				", sended " + qNum(d->pos);
#endif
			byte_count += byte_read;
		}
		if (byte_read < BLOCK_SIZE) //eof
			break; 
	}
	return 0;
}

int NetServerDataTransfer::get(NetMessage *message, int byte_received)
{
#ifdef DEBUG_NET_SERVER_DATA_TRANSFER
	qDebug() << "[NetServerDataTransfer::get] (peer " + 
		qNum(nh->handle_id().peer_id()) + ", index " + qNum(nh->handle_id().index()) + 
		", received " + qNum(byte_received);
#endif
	NetHandleData *d = message->sender->data<NetHandleData>();
	if (_file_size < 0) {
		if (!_stream->open())
			message->sender->call("on_error", 1, QByteArray("Unable to open stream"));
		else 
			_file_size = _stream->size();
	}
	if (_file_size >= 0 && (d->pos == 0 || d->pos - byte_received < SEND_SIZE)) //need more data
		_send_data(message->sender);
	return 0;
}
