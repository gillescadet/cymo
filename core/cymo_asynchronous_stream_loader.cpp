//Gilles Cadet (January 2010)

#include "cymo_asynchronous_stream_loader.h"

#include "cymo_data_stream.h"

#include <QtDebug>

using namespace CYMO;

//AsynchronousStreamLoader

AsynchronousStreamLoader::AsynchronousStreamLoader(DataStream *stream) : 
_stream(stream),
_status(ASLS_NONE)
{
}

AsynchronousStreamLoader::~AsynchronousStreamLoader()
{
}

void AsynchronousStreamLoader::start_load()
{
	if (_status != ASLS_NONE)
		return;
	if (_stream->open()) {
		_stream->reset();
		_status = ASLS_LOADING;
	}	
	else {
		_status = ASLS_ERROR;
		qWarning() << "[AsynchronousStreamLoader::start_load] unable to start load of " + _stream->stream_name();
	}
}

void AsynchronousStreamLoader::process()
{
	if (_status != ASLS_LOADING)
		return;
	while (!_stream->eos()) {
		char buffer[4096];
		const int byte_count = _stream->read(buffer, 4096);
		if (!byte_count)
			return;
		_data.append(buffer, byte_count);
	}
	if (_stream->eos()) {
		_stream->close();
		_status = ASLS_LOADED;
	}
}

void AsynchronousStreamLoader::unload()
{
	_stream->close();
	_data.clear();
	if (_status != ASLS_ERROR)
		_status = ASLS_NONE;
}

void AsynchronousStreamLoader::stop_load()
{
	unload();
}