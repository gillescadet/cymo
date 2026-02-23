//Gilles Cadet (January 2010)

#ifndef CYMO_ASYNCHRONOUS_STREAM_LOADER_H
#define CYMO_ASYNCHRONOUS_STREAM_LOADER_H

#include "cymo_core.h"

#include <QByteArray>

namespace CYMO
{

	class DataStream;

	enum CYMO_CORE_API AsynchronousStreamLoaderStatus
	{
		ASLS_NONE,
		ASLS_LOADING,
		ASLS_LOADED,
		ASLS_ERROR
	};

	//AsynchronousStreamLoader
	class CYMO_CORE_API AsynchronousStreamLoader
	{
	public:
		AsynchronousStreamLoader(DataStream *stream);
		virtual ~AsynchronousStreamLoader();

	public:
		const QByteArray &data() const { return _data; }		
		void process();
		void start_load();
		AsynchronousStreamLoaderStatus status() const { return _status; }
		void stop_load();
		void unload();

	private:
		DataStream *_stream;
		QByteArray _data;
		AsynchronousStreamLoaderStatus _status;

	};

}

#endif //CYMO_ASYNCHRONOUS_DATA_STREAM_LOADER_H