//Gilles Cafferdet (September 2009)

#include "cymo_net_client_data_transfer.h"
#include "cymo_net_handle.h"
#include "cymo_net_message.h"

#include <QtDebug>

//#define DEBUG_NET_CLIENT_DATA_TRANSFER

using namespace CYMO;

//NetClientDataTransfer

NetClientDataTransfer::NetClientDataTransfer(const QString &name) : NetObject(name),
_buffer(NULL),
_byte_received(0),
_byte_received_sended(-1),
_byte_remaining(0),
_running(false)
{
}

NetClientDataTransfer::~NetClientDataTransfer()
{
	if (_buffer) 
		delete [] _buffer;
}

int NetClientDataTransfer::elapsed_time() const
{
	return _time.elapsed();
}

void NetClientDataTransfer::get()
{
	if (!_byte_received)
		_time.start();
	_running = true;
	_update_server(get_main_handle());
}

void NetClientDataTransfer::pause()
{
	_running = false;
}

void NetClientDataTransfer::_update_server(NetHandle *nh)
{
	if (!_running) return;
	if (_byte_received_sended < _byte_received) {
		nh->call("get", _byte_received);
		_byte_received_sended = _byte_received;
	}
}

//Gilles Cadet (September 2009)
//_TODO: bench QByteArray copies performance (and other types likes QVector)

//Gilles Cadet (November 2009)
//OK: QByteArray (and many QT objects like QString, QVector, QImage...) use implicit sharing (copy only if needed)

int NetClientDataTransfer::on_new_block(NetMessage *message, QByteArray data, int remaining_size)
{
	Q_ASSERT_X((!_byte_received && !_byte_remaining) || _byte_remaining == data.size() + remaining_size, "NetClientDataTransfer::on_new_block", "bad remaining size");
	data_times.append(NetClientDataTime(_time.elapsed(), data.size()));
#ifdef DEBUG_NET_CLIENT_DATA_TRANSFER
	qDebug() << "[NetClientDataTransfer::on_new_block] res " + get_name() + 
		", received " + qNum(data.size()) + " bytes, remains " + qNum(remaining_size) + " bytes";
#endif
	if (!_buffer) _buffer = new unsigned char[data.size() + remaining_size];
	memcpy(_buffer + _byte_received, data.data(), data.size());
	_byte_received += data.size();
	_byte_remaining = remaining_size;	
	_update_server(message->sender);
	return 0;
}

void NetClientDataTransfer::save_stats(const QString &file_name)
{
	FILE *f = fopen(file_name.toAscii(), "wt");
	if (!f) return;
	int byte_received = 0;
	int last_elapsed_time = 0;
	for (int i = 0; i < data_times.size(); i++) {
		byte_received += data_times[i].byte_received;
		fprintf(f, "%d %d %d %d\n", data_times[i].elapsed_time, byte_received, data_times[i].elapsed_time  - last_elapsed_time, data_times[i].byte_received);
		last_elapsed_time = data_times[i].elapsed_time;
	}
	fclose(f);
}
