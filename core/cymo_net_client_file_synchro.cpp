//Gilles Cadet (November 2009)

#include "cymo_net_client_file_synchro.h"

#include "cymo_checksum.h"
#include "cymo_net_handle.h"

#include <QtDebug>
#include <QFile>

using namespace CYMO;

#define CYMO_NET_CLIENT_FILE_SYNCHRO_DEBUG

//NetClientFileSynchro

NetClientFileSynchro::NetClientFileSynchro(const QString &name) : NetObject(name),
_file(NULL),
_file_size(-1),
_remote_file_size(-1),
_byte_received(0),
_ready(false),
_error(false),
_compression(true)
{
#ifdef CYMO_NET_CLIENT_FILE_SYNCHRO_DEBUG
	qDebug() << "[NetClientFileSynchro::NetClientFileSynchro] " + name;
#endif
}

NetClientFileSynchro::~NetClientFileSynchro()
{
#ifdef CYMO_NET_CLIENT_FILE_SYNCHRO_DEBUG
	qDebug() << "[NetClientFileSynchro::~NetClientFileSynchro] " + name();
#endif
	if (_file)
		delete _file;
}

NetClientFileSynchroStatus NetClientFileSynchro::get()
{
	bool need_creation = false;
	if (_file_size < 0) { //check existing file
		QMutexLocker l(&_mutex);
		if (_file_size < 0) { //check again after mutex
			QFile read_file(name());
			if (read_file.open(QFile::ReadOnly)) {
				//compute ckecksum
				Checksum256 cs256;		
				unsigned char buffer[4096];
				while (!read_file.atEnd()) {
					const int read_size = read_file.read((char *)buffer, 4096);
					cs256.update(buffer, read_size);
				}
				_file_checksum = cs256.get();
				//compute size
				_file_size = read_file.size();
				read_file.close();
#ifdef CYMO_NET_CLIENT_FILE_SYNCHRO_DEBUG
				qDebug() << "[NetClientFileSynchro::get] checksum " + _file_checksum + ", size " + qNum(_file_size);
#endif
			}
			else {
#ifdef CYMO_NET_CLIENT_FILE_SYNCHRO_DEBUG
				qDebug() << "[NetClientFileSynchro::get] no cache";
#endif
				_file_size = 0;
			}
			_compare_checkum();
		}
	}
	return _ready ? NCFSS_READY : (_error ? NCFSS_ERROR : NCFSS_NOT_READY);
}

void NetClientFileSynchro::_query_blocks(int block_count)
{
	const int _max_block = __min(_bins.size(), _block_pos + block_count);
	for (int i = _block_pos; i < _max_block; i++)
		_bins[i] = 1;
	_block_query_count += block_count;
	get_main_handle()->call("get", _block_pos, block_count, BLOCK_SIZE, _compression);			
#ifdef CYMO_NET_CLIENT_FILE_SYNCHRO_DEBUG
	qDebug() << "[NetClientFileSynchro::_query_blocks] query first_block " + qNum(_block_pos) + ", block_count " + qNum(block_count);
#endif
	_block_pos += block_count;
}

void NetClientFileSynchro::_compare_checkum() //must be protected by caller
{	
	if (_file_size >= 0 && _remote_file_size >= 0) {
		if (_file_size == _remote_file_size && _file_checksum == _remote_file_checksum) //same file
			_ready = true;
		else { //different file
			_bins.fill(0, (_remote_file_size + BLOCK_MASK) >> BLOCK_BIT_COUNT);
			_block_pos = 0;
			_block_query_count = 0;
			_block_receive_count = 0;
			_query_blocks(2 * BLOCK_PREFETCH_COUNT);
		}
	}
}

int NetClientFileSynchro::on_checksum(NetMessage *message, QByteArray file_checksum, int file_size)
{
	QMutexLocker l(&_mutex);
	_remote_file_checksum = file_checksum;
	_remote_file_size = file_size;
#ifdef CYMO_NET_CLIENT_FILE_SYNCHRO_DEBUG
	qDebug() << "[NetClientFileSynchro::on_checksum] remote checksum " + _remote_file_checksum + ", remote size " + qNum(_remote_file_size);
#endif
	_compare_checkum();
	return 0;
}

//Gilles Cadet (November 2009)
//TODO: file writing may be done asynchronously

int NetClientFileSynchro::on_new_block(NetMessage *message, int block, QByteArray data, bool compressed)
{
#ifdef CYMO_NET_CLIENT_FILE_SYNCHRO_DEBUG
	qDebug() << "[NetClientFileSynchro::on_new_block] receive block " + qNum(block);
#endif
	if (_ready || _error)
		return 0;
	if (!_file) { //create file for reception
		_file = new QFile(name());
		if (!_file->open(QFile::WriteOnly)) {
			delete _file;
			_file = NULL;
			_error = true;
			qCritical() << "Can not create file " + name();			
			return 0;
		}
#ifdef CYMO_NET_CLIENT_FILE_SYNCHRO_DEBUG
		qDebug() << "[NetClientFileSynchro::on_new_block] create file " + name();
#endif
	}
	QByteArray *write_data = &data;
	QByteArray uncompressed_data;
	if (compressed) { //uncompression
		uncompressed_data = qUncompress(data);
		write_data = &uncompressed_data;
	}
	//block organization
	const int pos = block * BLOCK_SIZE;
	Q_ASSERT_X(_bins[block] == (char)1, "NetClientFileSynchro::on_new_block", "block not queried");
	_bins[block] = 2; //block received
	_block_receive_count++;
	if (_block_query_count - _block_receive_count < BLOCK_PREFETCH_COUNT)
		_query_blocks(BLOCK_PREFETCH_COUNT);
	//save data
	_file->seek(pos);
	_file->write(*write_data);
	_byte_received += write_data->size();
	const bool ready = _byte_received == _remote_file_size;
	if (ready) {
		_file->close();
		delete _file;
		_file = NULL;
		_ready = true; //this variable must be setted at the end of all
	}
	return 0;
}

float NetClientFileSynchro::progression() const
{
	if (_ready)
		return 1.0f;
	if (_error)
		return 0.0f;
	if (_byte_received > 0 && _remote_file_size > 0)
		return (float)_byte_received /_remote_file_size;
	return 0.0f;
}

void NetClientFileSynchro::set_compression(bool active)
{
	_compression = active;
}

QByteArray NetClientFileSynchro::bins()
{
	return _bins;
}