//Gilles Cadet (January 2010)

#ifndef CYMO_NET_CLIENT_REMOTE_FILE
#define CYMO_NET_CLIENT_REMOTE_FILE

#include "cymo_core.h"

#include "cymo_data_stream.h"
#include "cymo_net_client_file_synchro.h"

namespace CYMO
{

	class FileStream;

	//NetClientRemoteFile
	class CYMO_CORE_API NetClientRemoteFile : public NetClientFileSynchro, public DataStream
	{
	public:
		NetClientRemoteFile(const QString &name);
		virtual ~NetClientRemoteFile();

	public: //overriden from DataStream
		void close();
		bool eos();
		bool open();
		size_t read(char *buffer, size_t len);
		bool remote();
		bool seek(size_t offset, int seek_op = SEEK_SET);
		size_t size();
		size_t tell();

	private:
		bool _error;
		FileStream *_file;
	};

}

#endif //CYMO_NET_CLIENT_REMOTE_FILE