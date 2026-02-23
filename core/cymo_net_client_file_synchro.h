//Gilles Cadet (November 2009)

#ifndef CYMO_NET_CLIENT_FILE_SYNCHRO_H
#define CYMO_NET_CLIENT_FILE_SYNCHRO_H

#include "cymo_core.h"

#include "cymo_net_object.h"

#include <QByteArray>
#include <QMutex>

class QFile;

namespace CYMO
{

	class NetMessage;

	//NetClientFileSynchroStatus
	enum CYMO_CORE_API NetClientFileSynchroStatus
	{
		NCFSS_ERROR		= -1,
		NCFSS_NOT_READY	= 0,
			NCFSS_READY		= 1
	};

	//NetClientFileSynchro
	class CYMO_CORE_API NetClientFileSynchro : public NetObject
	{
	public:
		static const int BLOCK_BIT_COUNT		= 12; //4ko
		static const int BLOCK_SIZE				= 1 << BLOCK_BIT_COUNT;
		static const int BLOCK_MASK				= BLOCK_SIZE - 1;
		static const int BLOCK_PREFETCH_COUNT	= 8; //32ko

	public:
		NetClientFileSynchro(const QString &name);
		virtual ~NetClientFileSynchro();

	public:		
		QByteArray bins();
		int byte_received() const { return _byte_received; }
		bool compression() const { return _compression; }		
		bool error() const { return _error; }
		NetClientFileSynchroStatus get();
		float progression() const;
		void set_compression(bool active);
		int size() const { return _remote_file_size >= 0 ? _remote_file_size : 0; }

	public: //slot
		int on_checksum(NetMessage *message, QByteArray file_checksum, int file_size);
		int on_new_block(NetMessage *message, int block, QByteArray data, bool compressed);

	public:
		void _compare_checkum();
		void _query_blocks(int block_count);

	private:
		QMutex _mutex;
		QFile *_file;
		QByteArray _file_checksum;
		volatile int _file_size;
		QByteArray _remote_file_checksum;
		int _remote_file_size;
		int _byte_received;
		volatile bool _ready;
		volatile bool _error;
		QByteArray _bins;
		int _block_pos;
		int _block_query_count;
		int _block_receive_count;
		volatile bool _compression;
	};

}

#endif //CYMO_NET_CLIENT_FILE_SYNCHRO_H