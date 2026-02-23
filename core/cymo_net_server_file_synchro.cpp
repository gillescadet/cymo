//Gilles Cadet (November 2009)

#include "cymo_net_server_file_synchro.h"

#include "cymo_checksum.h"
#include "cymo_local_memory.h"
#include "cymo_net_handle.h"
#include "cymo_net_message.h"

#include <QFile>
#include <QtDebug>

//#define CYMO_NET_SERVER_FILE_SYNCHRO_DEBUG
#define CYMO_NET_SERVER_FILE_SYNCHRO_NO_COMPRESSION

using namespace CYMO;

//NetServerFileSynchro

NetServerFileSynchro::NetServerFileSynchro(const QString &name) : NetObject(name),
_file(NULL),
_file_size(-1)
{
}

NetServerFileSynchro::~NetServerFileSynchro()
{
	if (_file)
		delete _file;
}

void NetServerFileSynchro::on_attach(NetHandle *nh)
{
	if (!_file) {
		_file = new QFile(name());
		if (!_file->open(QFile::ReadOnly)) {
			delete _file;
			_file = NULL;
			nh->send_error(1, "Unable to open stream");
			qCritical() << "Can not open file " + name();			
			return;
		}
		else { //compute checksum
			Checksum256 cs256;		
			unsigned char buffer[4096];
			while (!_file->atEnd()) {
				const int read_size = _file->read((char *)buffer, 4096);
				cs256.update(buffer, read_size);
			}
			_file_checksum = cs256.get();
			//compute size
			_file_size = _file->size();
#ifdef CYMO_NET_SERVER_FILE_SYNCHRO_DEBUG
			qDebug() << "[NetClientFileSynchro::on_attach] checksum " + _file_checksum + ", size " + qNum(_file_size);
#endif
		}
	}
	//send checksum
	nh->call("on_checksum", _file_checksum, _file_size);
}

int NetServerFileSynchro::get(NetMessage *message, int first_block, int block_count, int block_size, bool compress)
{
#ifdef CYMO_NET_SERVER_FILE_SYNCHRO_NO_COMPRESSION
	compress = false;
#endif
	if (!_file)
		return -1;
#ifdef CYMO_NET_SERVER_FILE_SYNCHRO_DEBUG
	qDebug() << "[NetClientFileSynchro::get] first_block " + qNum(first_block) + 
		", block_count " + qNum(block_count) +
		", block_size " + qNum(block_size);
#endif

	LocalMemory<unsigned char> buffer(block_count * block_size);
	_file->seek(first_block * block_size);
	for (; block_count > 0 && !_file->atEnd(); first_block++, --block_count) {		
		const int read_size = _file->read((char *)buffer.data(), block_size);
		if (compress) {
			QByteArray compressed_data = qCompress(buffer, read_size, 9);
			message->sender->call("on_new_block", first_block, compressed_data, true);
#ifdef CYMO_NET_SERVER_FILE_SYNCHRO_DEBUG
			qDebug() << "[NetClientFileSynchro::get] send block " + qNum(first_block) + 
				", size " + qNum(read_size) +
				", compressed size " + qNum(compressed_data.size());
#endif
		}
		else {
			message->sender->call("on_new_block", first_block, QByteArray::fromRawData((char *)buffer.data(), read_size), false);
#ifdef CYMO_NET_SERVER_FILE_SYNCHRO_DEBUG
			qDebug() << "[NetClientFileSynchro::get] send block " + qNum(first_block) + 
				", size " + qNum(read_size);
#endif
		}
	}
	return 0;
}
