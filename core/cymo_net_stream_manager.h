//Gilles Cadet (January 2010)

#ifndef CYMO_NET_STREAM_MANAGER_H
#define CYMO_NET_STREAM_MANAGER_H

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QSize>
#include <QVector>

namespace CYMO
{

	class ArchiveItem;
	class DataStream;
	class NetStreamPack;

	//NetStreamManager
	class CYMO_CORE_API NetStreamManager : public Singleton<NetStreamManager>
	{
	public:
		NetStreamPack *create_stream_pack();
		void destroy_stream_pack(NetStreamPack *pack);
		NetStreamPack *get_global_stream_pack();		
		DataStream *get_stream(NetStreamPack *_pack, const QString &stream_url);
		DataStream *get_stream(NetStreamPack *_pack, ArchiveItem *archive_item, int &byte_count, QSize &image_size);

	public:
		NetStreamManager();
		virtual ~NetStreamManager();

	private:
		NetStreamPack *_global_pack;
		QVector<NetStreamPack *> _packs;

		friend class Singleton<NetStreamManager>;
	};

}

#endif //CYMO_NET_STREAM_MANAGER_H