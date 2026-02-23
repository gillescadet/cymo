//Gilles Cadet (August 2009)

#include "cymo_net_server_data_stream.h"
#include "cymo_file_stream.h"
#include "cymo_net_handle.h"
#include "cymo_net_message.h"

#include <QtDebug>

//#define DEBUG_NET_SERVER_DATA_STREAM

using namespace CYMO;

//NetServerDataStream

NetServerDataStream::NetServerDataStream(const QString &name) : NetObject(name),
_stream(new FileStream(name)),
_file_size(-1),
_buffer(NULL),
_buffer_size(0)
{
#ifdef DEBUG_NET_SERVER_DATA_STREAM
	qDebug() << "[NetServerDataStream::NetServerDataStream] name " + _stream->stream_name();
#endif
}

NetServerDataStream::~NetServerDataStream()
{
#ifdef DEBUG_NET_SERVER_DATA_STREAM
	qDebug() << "[NetServerDataStream::~NetServerDataStream] name " + _stream->stream_name();
#endif
	delete _stream;
	if (_buffer)
		delete [] _buffer;
}


int NetServerDataStream::get(NetMessage *message, int pos, int len, int block_size)
{
	if (_file_size < 0) { //get file size
		if (!_stream->open())
			message->sender->send_error(1, QByteArray("Unable to open stream"));
		else 
			_file_size = _stream->size();
	}
	int pos_min = pos, pos_max = pos + len;
#ifdef DEBUG_NET_SERVER_DATA_STREAM
	qDebug() << "[NetServerDataStream::get] (peer " + 
		qNum(message->sender->handle_id().peer_id()) + ", index " + qNum(message->sender->handle_id().index()) + 
		", min " + qNum(pos_min) + 
		", max " + qNum(pos_max),
		", block_size " + qNum(block_size);
#endif
	if (pos_min >= 0 && pos_min < pos_max && pos_min < _file_size) { //read data		
		if (block_size <= 0) 
			block_size = len;
		if (block_size > _buffer_size) {
			if (_buffer)
				delete [] _buffer;
			_buffer = new char[block_size];
			_buffer_size = block_size;
		}
		_stream->seek(pos_min);
		do { //send data by blocks
			const int byte_read = _stream->read(_buffer, __min(len, block_size));		
			if (byte_read) {			
				QByteArray ba(_buffer, byte_read);				
				message->sender->call("on_new_block", pos_min, ba, _file_size - pos_min - byte_read);
				pos_min += byte_read;
				len -= byte_read;
#ifdef DEBUG_NET_SERVER_DATA_STREAM
				qDebug() << "[NetServerDataStream::_send_data] (peer " + 
					qNum(message->sender->handle_id().peer_id()) + ", index " + qNum(message->sender->handle_id().index()) + 
					", sended " + qNum(pos_min);
#endif
			}
			if (byte_read < block_size) //eof
				break; 
		} while (len > 0);
	}
	return 0;
}
