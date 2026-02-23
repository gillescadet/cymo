//Gilles Cadet (November 2009)

#ifndef CYMO_NET_SERVER_FILE_SYNCHRO_H
#define CYMO_NET_SERVER_FILE_SYNCHRO_H

#include "cymo_core.h"

#include "cymo_net_object.h"

class QFile;

namespace CYMO
{

	class NetMessage;

	//NetServerFileSynchro
	class CYMO_CORE_API NetServerFileSynchro : public NetObject
	{
	public:
		NetServerFileSynchro(const QString &name);
		virtual ~NetServerFileSynchro();

	public: //overriden from NetObject
		void on_attach(NetHandle *nh);

	public: //slots
		int get(NetMessage *message, int first_block, int block_count, int block_size, bool compress);

	public:
		QFile *_file;
		QByteArray _file_checksum;
		int _file_size;

	};

}

#endif //CYMO_NET_SERVER_FILE_SYNCHRO_H