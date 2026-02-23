//Gilles Cadet (January 2010)

#include "cymo_net_client_remote_file.h"

#include "cymo_file_stream.h"

#include <QtDebug>

using namespace CYMO;

NetClientRemoteFile::NetClientRemoteFile(const QString &name) : NetClientFileSynchro(name + ".cache"), DataStream(name + ".cache"),
_error(false),
_file(NULL)
{
}

NetClientRemoteFile::~NetClientRemoteFile()
{
	close();
	if (_file)
		delete _file;
}

void NetClientRemoteFile::close()
{
	if (_file)
		_file->close();
}

bool NetClientRemoteFile::eos()
{
	if (!_file)
		return false;
	return _file->eos();
}

bool NetClientRemoteFile::open()
{
	return true;
}

size_t NetClientRemoteFile::read(char *buffer, size_t len)
{
	if (_error)
		return 0;
	if (!_file) { //not ready
		NetClientFileSynchroStatus status = get();
		if (status == NCFSS_ERROR) {
			_error = true;
			return 0;
		}
		if (status == NCFSS_NOT_READY)
			return 0;
	}
	if (!_file) { //first time ready, open the file
		_file = new FileStream(name());
		if (!_file->open()) {
			delete _file;
			_file = NULL;
			_error = true;
			qCritical() << "[NetClientRemoteFile::read] Can not open file " + name();			
			return 0;
		}
	}
	//ready, read the file
	return _file->read(buffer, len);
}

bool NetClientRemoteFile::remote()
{
	return !_file;
}

bool NetClientRemoteFile::seek(size_t offset, int seek_op)
{
	if (!_file)
		return false;
	return _file->seek(offset, seek_op);
}

size_t NetClientRemoteFile::size()
{
	return NetClientFileSynchro::size();
}

size_t NetClientRemoteFile::tell()
{
	if (!_file)
		return 0;
	return _file->tell();
}

