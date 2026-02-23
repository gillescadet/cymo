//Gilles Cadet (August 2009)

#include "cymo_net_client_data_stream.h"
#include "cymo_net_handle.h"

#include <QBitArray>
#include <QCoreApplication>
#include <QPair>
#include <QtDebug>
#include <QMutexLocker>

//#define DEBUG_NET_CLIENT_DATA_STREAM

using namespace CYMO;

//NetClientDataStream

NetClientDataStream::NetClientDataStream(const QString &name) : DataStream(name), NetObject(name),
_opened(false)
{
#ifdef CYMO_NET_CLIENT_DATA_STREAM_IN_FILE
	_f = NULL;
#endif
	_reset();
}

NetClientDataStream::~NetClientDataStream()
{
	QMutexLocker l(&_mutex);
	if (_opened)
		_reset();
}

void NetClientDataStream::close()
{
	QMutexLocker l(&_mutex);
	if (_opened)
		_reset();
}

bool NetClientDataStream::eos()
{
	if (!_opened)
		return false;
	return _pos == _file_size;
}

bool NetClientDataStream::open()
{
	QMutexLocker l(&_mutex);
	if (!_opened) {
		_reset();
#ifdef CYMO_NET_CLIENT_DATA_STREAM_IN_FILE
		const QString temp_file_name = name() + ".cache";
		_f = new QFile(temp_file_name);	
		if (!_f->open(QIODevice::ReadWrite)) {
			delete _f;
			_f = NULL;
			_opened = false;
		}	
		else 
			_opened = true;
#else
		_opened = true;
#endif
	}
	return _opened;
}

size_t NetClientDataStream::read(char *buffer, size_t len)
{
	QMutexLocker l(&_mutex);
	if (!_opened)
		return 0;
	if (_file_size >= 0) //limit len to real file size if available
		len = __min(_pos + len, _file_size) - _pos;
	if (_pos < 0 || len <= 0) //nonsense
		return 0;
	const int pos_max_read = _pos + len - 1;
	int pos_max_fetch;
	if (_file_size >= 0) //limit len to real file size if available
		pos_max_fetch = __min(_pos + len + FETCH_SIZE, _file_size) - 1;
	else
		pos_max_fetch = _pos + len + FETCH_SIZE - 1;
#ifdef DEBUG_NET_CLIENT_DATA_STREAM
	qDebug() << "[NetClientDataStream::read] res " + get_name() + 
		", pos " + qNum(_pos) + " bytes" + 
		", pos_max_read " + qNum(pos_max_read+1) + " bytes" + 
		", pos_max_fetch " + qNum(pos_max_fetch+1) + " bytes";
#endif
	const int slot_min = _pos >> SLOT_BIT_COUNT;
	const int slot_max_read = pos_max_read >> SLOT_BIT_COUNT;
	const int slot_max_fetch = pos_max_fetch >> SLOT_BIT_COUNT;
	QVector< QPair<int, int> > queries;
	bool empty_zone = false;
	bool waiting_data = false;
	for (int sid = slot_min; sid <= slot_max_fetch; sid++) { //check slots
		if (!_slots.contains(sid)) { //no slot: begin a query
			if (!empty_zone) {
				queries.append(qMakePair(sid, slot_max_fetch));
				empty_zone = true;
			}
			_slots.insert(sid, 0); //create an empty slot to mark pending query
		}
		else { //valid slot
			if (empty_zone) { //close current query
				queries.last().second = sid-1;
				empty_zone = false;
			}
			if (!_slots.value(sid, 0)) //no data in slot: pending query
				waiting_data |= sid <= slot_max_read; //mark waiting data flag if data needed immediatly
		}
	}
	if (!queries.empty()) { //some data are neaded
		NetHandle *nh = get_main_handle();
		for (int i = 0; i < queries.size(); i++) {
			nh->call("get", queries[i].first * SLOT_SIZE, (queries[i].second - queries[i].first + 1) * SLOT_SIZE, BLOCK_SIZE);
#ifdef DEBUG_NET_CLIENT_DATA_STREAM
			qDebug() << "[NetClientDataStream::read] res #" + qNum(i) + " HID " + qNum((int)this) + " " + get_name() + 
				", pos_min " + qNum(queries[i].first * SLOT_SIZE) + " bytes" + 
				", len " + qNum((queries[i].second - queries[i].first + 1) * SLOT_SIZE) + " bytes";
#endif
		}
		return 0;
	}
	else if (waiting_data) { //waiting for data
#ifdef DEBUG_NET_CLIENT_DATA_STREAM
		qDebug() << "[NetClientDataStream::read] res " + get_name() + ", waiting data";			
#endif
		return 0;
	}
	//all needed data are ready	
	Q_ASSERT_X(_file_size, "NetClientDataStream::read", "unknown file size");
	if (buffer) {		
#ifdef CYMO_NET_CLIENT_DATA_STREAM_IN_FILE
		_f->seek(_pos);
		const int byte_read = _f->read(buffer, len);
		Q_ASSERT_X(len == byte_read, "NetClientDataStream::read", "out of bounds");
#else
		int cur_pos = _pos;
		int cur_len = len;
		for (int sid = slot_min; sid <= slot_max_read; sid++) { //copy data
			int offset = cur_pos & SLOT_MASK; //modulo
			const int byte_read = __min(cur_len, SLOT_SIZE - offset);
			memcpy(buffer, _slots.value(sid) + offset, byte_read);
			buffer += byte_read;
			cur_pos += byte_read;
			cur_len -= byte_read;			
		}	
		Q_ASSERT_X(cur_len == 0, "NetClientDataStream::read", "out of bounds");
#endif
	}
	_pos += len;
#ifdef DEBUG_NET_CLIENT_DATA_STREAM
	qDebug() << "[NetClientDataStream::read] res " + get_name() + 
		", new pos " + qNum(_pos) + " bytes" + 
		", read len " + qNum(len) + " bytes";
#endif
	return len;
}

bool NetClientDataStream::remote()
{
	return _file_size < 0 || _byte_received < _file_size;
}

void NetClientDataStream::_reset() //must be protected by caller
{
#ifdef CYMO_NET_CLIENT_DATA_STREAM_IN_FILE
	if (_f) {//close previous file
		_f->close();
		delete _f;
	}
#else
	QList<char *> buffers = _slots.values();
	for (int i = 0; i < buffers.size(); i++)
		if (buffers[i])
			delete [] buffers[i];
#endif
	_pos = 0;
	_file_size = -1;
	_byte_received = 0;
	_slots.clear();
	_slot_max = 0;
}

bool NetClientDataStream::seek(size_t offset, int seek_op)
{
	if (!_opened)
		return false;
	QMutexLocker l(&_mutex);
	switch(seek_op) {
		case SEEK_CUR: _pos += offset; break;
		case SEEK_END: _pos = _file_size + offset; break;
		case SEEK_SET: _pos = offset; break;
	}
	_pos = __max(_pos, 0);
	if (_file_size >= 0)
		_pos = __min(_pos, _file_size);
	return _pos;
}

size_t NetClientDataStream::size()
{
	if (!_opened)
		return 0;
	return _file_size >= 0 ? _file_size : 0;
}

size_t NetClientDataStream::tell()
{
	if (!_opened)
		return 0;
	return _pos;
}

int NetClientDataStream::on_new_block(NetMessage *message, int pos, QByteArray data, int remaining_size)
{
	QMutexLocker l(&_mutex);
	if (!_opened)
		return -1;
	if (_slots.empty()) //reset done
		return -1;
	if (_file_size < 0) //update file size
		_file_size = pos + data.size() + remaining_size;
	Q_ASSERT_X(_file_size == pos + data.size() + remaining_size, "NetClientDataStream::on_new_block", "bad remaining size");
#ifdef DEBUG_NET_CLIENT_DATA_STREAM
	qDebug() << "[NetClientDataStream::on_new_block] res " + get_name() + 
		", pos " + qNum(pos) + " bytes" + 
		", received " + qNum(data.size()) + " bytes" + 
		", remains " + qNum(remaining_size) + " bytes";
#endif
#ifndef QT_NO_DEBUG
	Q_ASSERT_X((pos & SLOT_MASK) == 0, "NetClientDataStream", "bad block pos");
	Q_ASSERT_X(remaining_size == 0 || (data.size() & SLOT_MASK) == 0, "NetClientDataStream", "bad block size");
#endif
	const int first_slot = pos >> SLOT_BIT_COUNT;
	const int last_slot = first_slot + ((data.size()-1) >> SLOT_BIT_COUNT);
	_slot_max = __max(_slot_max, last_slot);
#ifdef CYMO_NET_CLIENT_DATA_STREAM_IN_FILE
	for (int sid = first_slot; sid <= last_slot; sid++) {		
		Q_ASSERT_X(_slots.contains(sid), "NetClientDataStream::on_new_block", "no valid slot");
		Q_ASSERT_X(!_slots.value(sid, 0), "NetClientDataStream::on_new_block", "not empty slot");
		_slots[sid] = 0xFF;
	}
	_f->seek(pos);
	_f->write(data.data(), data.size());
#else
	char *src = data.data();
	int data_size = data.size();
	for (int sid = first_slot; sid <= last_slot; sid++) {		
		Q_ASSERT_X(_slots.contains(sid), "NetClientDataStream::on_new_block", "no valid slot");
		Q_ASSERT_X(!_slots.value(sid, 0), "NetClientDataStream::on_new_block", "not empty slot");
		char *buffer = new char[SLOT_SIZE];
		memcpy(buffer, src, __min(SLOT_SIZE, data_size));
		src += SLOT_SIZE;
		data_size -= SLOT_SIZE;
		_slots[sid] = buffer;
#ifdef DEBUG_NET_CLIENT_DATA_STREAM
		qDebug() << "[NetClientDataStream::on_new_block] res " + get_name() + 
		", use slot " + qNum(sid);
#endif
	}	
	Q_ASSERT_X(data_size <= 0, "NetClientDataStream::on_new_block", QString().sprintf("bad data size: %d", data_size).toAscii());
#endif
	_byte_received += data.size();
#ifdef DEBUG_NET_CLIENT_DATA_STREAM
	qDebug() << "[NetClientDataStream::on_new_block] res " + get_name() + 
		", byte received " + qNum(_byte_received) + " bytes";
#endif
	return 0;
}


void NetClientDataStream::save_to_file(const QString &file_name)
{
	QMutexLocker l(&_mutex);
	if (!_opened)
		return;
#ifndef CYMO_NET_CLIENT_DATA_STREAM_IN_FILE
	FILE *f = fopen(file_name.toAscii(), "wb");
	if (f) {
		char empty_buffer[SLOT_SIZE];
		memset(empty_buffer, 0, SLOT_SIZE);
		int data_size;
		if (_file_size < 0) 
			data_size = (_slot_max + 1) * SLOT_SIZE;
		else 
			data_size = _file_size;
		const int last_slot = (data_size-1) >> SLOT_BIT_COUNT;
		for (int sid = 0; sid <= last_slot; sid++) {		
			const int slot_size = __min(SLOT_SIZE, data_size);
			if (_slots.contains(sid) && _slots.value(sid, 0)) //write data to file
				fwrite(_slots.value(sid), slot_size, 1, f);
			else //write empty space to file
				fwrite(empty_buffer, slot_size, 1, f);
			data_size -= SLOT_SIZE;
		}
		fclose(f);
	}	
#endif
}

void NetClientDataStream::bins(QBitArray &image) const
{
	if (!_opened)
		return;
	image.clear();
	if (_file_size <= 0)
		return;
	const int last_slot = (_file_size-1) >> SLOT_BIT_COUNT;
	image.resize((last_slot+1)*2);
#ifdef CYMO_NET_CLIENT_DATA_STREAM_IN_FILE
	for (QHash<int, char>::const_iterator it = _slots.begin(); it != _slots.end(); it++) {
#else
	for (QHash<int, char *>::const_iterator it = _slots.begin(); it != _slots.end(); it++) {
#endif
		const int bit_id = it.key() << 1;
		image.setBit(bit_id, true);
		image.setBit(bit_id+1, it.value() != 0);
	}
}