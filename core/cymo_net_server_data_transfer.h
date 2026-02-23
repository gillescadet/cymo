//Gilles Cadet (September 2009)

#ifndef CYMO_NET_SERVER_DATA_TRANSFER_H
#define CYMO_NET_SERVER_DATA_TRANSFER_H

#include "cymo_core.h"
#include "cymo_net_object.h"

namespace CYMO
{
	
	class FileStream;
	class NetHandle;
	class NetMessage;

	//NetServerDataTransfer
	class CYMO_CORE_API NetServerDataTransfer : public NetObject
	{
	public:
		NetServerDataTransfer(const QString &name);
		virtual ~NetServerDataTransfer();

	public:
		static const int BLOCK_SIZE = 128 * 1024;
		static const int SEND_SIZE = 1024 * 1024;

	public: //slot
		int get(NetMessage *message, int byte_received);

	private:
		int _send_data(NetHandle *nh);

	private:
		FileStream *_stream;
		int _file_size;
		char *_buffer;
	};

}

#endif //CYMO_NET_SERVER_DATA_TRANSFER_H