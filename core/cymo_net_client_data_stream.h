//Gilles Cadet (August 2009)

#ifndef CYMO_NET_CLIENT_DATA_STREAM_H
#define CYMO_NET_CLIENT_DATA_STREAM_H

#include "cymo_core.h"
#include "cymo_net_object.h"
#include "cymo_data_stream.h"

#include <QHash>
#include <QMutex>
#include <QTemporaryFile>
#include <QTime>
#include <QVector>

class QBitArray;

#define CYMO_NET_CLIENT_DATA_STREAM_IN_FILE

namespace CYMO
{

	class NetHandle;
	class NetMessage;

	//NetClientDataStream
	class CYMO_CORE_API NetClientDataStream : public NetObject, public DataStream
	{
	public:
		NetClientDataStream(const QString &name);
		virtual ~NetClientDataStream();

	public:
		static const int SLOT_BIT_COUNT = 11;
		static const int SLOT_SIZE = 1 << SLOT_BIT_COUNT; //2 kio
		static const int SLOT_MASK = SLOT_SIZE-1;
		static const int BLOCK_SIZE = 8 * SLOT_SIZE; //16 kio
		static const int FETCH_SIZE = 64 * SLOT_SIZE; //128 kio
	
	public:
		void bins(QBitArray &image) const;
		int byte_received() const { return _byte_received; }

	public:	//overriden from DataStream
		void close();
		bool eos();		
		bool open();
		size_t read(char *buffer, size_t len);		
		bool remote();
		void save_to_file(const QString &file_name);
		bool seek(size_t offset, int seek_op = SEEK_SET);
		size_t size();
		size_t tell();

	public: //slots
		int on_new_block(NetMessage *message, int pos, QByteArray data, int remaining_size);

	private:
		void _reset();

	private:
		QMutex _mutex;
#ifdef CYMO_NET_CLIENT_DATA_STREAM_IN_FILE
		QHash<int, char> _slots;
		QFile *_f;
#else
		QHash<int, char *> _slots;
#endif
		int _pos;
		int _file_size;
		int _byte_received;
		int _slot_max;
		bool _opened;
	};

}

#endif //CYMO_NET_CLIENT_DATA_STREAM_H