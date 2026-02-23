//Gilles Cadet (January 2010)

#include "cymo_net_stream_manager.h"

#include "cymo_archive.h"
#include "cymo_archive_manager.h"
#include "cymo_file_stream.h"
#include "cymo_net_client_data_stream.h"
#include "cymo_net_client_remote_file.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_stream_pack.h"

#include <QCoreApplication>
#include <QUrl>

using namespace CYMO;

//NetStreamManager

template<>
NetStreamManager *Singleton<NetStreamManager>::_instance = NULL;

NetStreamManager::NetStreamManager() : 
_global_pack(NULL)
{
}

NetStreamManager::~NetStreamManager()
{
	for (int i = 0; i < _packs.size(); i++) 
		delete _packs[i];
}

NetStreamPack *NetStreamManager::create_stream_pack()
{
	NetStreamPack *pack = new NetStreamPack();
	_packs.append(pack);
	return pack;
}

void NetStreamManager::destroy_stream_pack(NetStreamPack *pack)
{
	const int index = _packs.indexOf(pack);
	if (index >= 0) {
		_packs.remove(index);
		delete pack;
	}
}

NetStreamPack *NetStreamManager::get_global_stream_pack()
{
	if (!_global_pack)
		_global_pack = create_stream_pack();
	return _global_pack;
}

DataStream *NetStreamManager::get_stream(NetStreamPack *_pack, const QString &stream_url)
{	
	const QUrl url(stream_url);
	if (url.scheme() == NetHandle::SCHEME) { //remote file
		NetHandle *nh = NetClientHandleFactory::instance()->create_handle(stream_url);
		if (nh) {
			NetObject *no = nh->object();
			if (no) {
				//If this list have to grow again, it'll be better to add a generic stream property on the net object...
				NetClientDataStream *client_data_stream = dynamic_cast<NetClientDataStream *>(no);
				if (client_data_stream) {
					_pack->add(nh);
					return client_data_stream;				
				}
				NetClientRemoteFile *client_remote_file = dynamic_cast<NetClientRemoteFile *>(no);
				if (client_remote_file) {
					_pack->add(nh);
					return client_remote_file;				
				}
			}
			NetClientHandleFactory::instance()->destroy_handle(nh);			
		}
		return NULL;
	}
	//local file
	QString file_name;
	if (url.scheme().isEmpty())
		file_name = QCoreApplication::applicationDirPath() + stream_url;
	else
		file_name = stream_url;
	DataStream *stream = new FileStream(file_name);
	_pack->add(stream);
	return stream;
}

DataStream *NetStreamManager::get_stream(NetStreamPack *_pack, ArchiveItem *archive_item, int &byte_count, QSize &image_size)
{
	byte_count = archive_item->properties().value("byte_count", 0).toInt();
	image_size.setWidth(archive_item->properties().value("width", 0).toInt());
	image_size.setHeight(archive_item->properties().value("height", 0).toInt());	
	return get_stream(_pack, archive_item->url());	
}