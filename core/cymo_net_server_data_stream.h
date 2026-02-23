//Gilles Cadet (August 2009)

#ifndef CYMO_NET_SERVER_DATA_STREAM_H
#define CYMO_NET_SERVER_DATA_STREAM_H

#include "cymo_core.h"
#include "cymo_net_object.h"

namespace CYMO
{
	
	class DataStream;
	class NetMessage;

	//NetServerDataStream
	class CYMO_CORE_API NetServerDataStream : public NetObject
	{
	public:
		NetServerDataStream(const QString &name);
		virtual ~NetServerDataStream();

	public: //slot
		int get(NetMessage *message, int pos, int len, int block_size);

	private:
		DataStream *_stream;
		int _file_size;	
		char *_buffer;
		int _buffer_size;
	};

}

#endif //CYMO_NET_SERVER_DATA_STREAM_H