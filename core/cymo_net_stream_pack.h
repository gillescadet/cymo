//Gilles Cadet (January 2010)

#ifndef CYMO_NET_STREAM_PACK_H
#define CYMO_NET_STREAM_PACK_H

#include "cymo_core.h"

#include <QVector>

namespace CYMO
{

	class DataStream;
	class NetHandle;

	//NetStreamPack
	class CYMO_CORE_API NetStreamPack
	{
	public:
		void add(NetHandle *_handle);
		void add(DataStream *_stream);
		void clear();

	private:
		NetStreamPack();
		virtual ~NetStreamPack();

	private:
		QVector<NetHandle *> _handles;
		QVector<DataStream *> _data_streams;		

		friend class NetStreamManager;
	};

}

#endif //CYMO_NET_STREAM_PACK_H