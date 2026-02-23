//Gilles Cadet (January 2010)

#include "cymo_net_stream_pack.h"

#include "cymo_net_handle_factory.h"

using namespace CYMO;

//NetStreamPack

NetStreamPack::NetStreamPack()
{
}

NetStreamPack::~NetStreamPack()
{
	clear();
}

void NetStreamPack::add(NetHandle *_handle)
{
	_handles.append(_handle);
}

void NetStreamPack::add(DataStream *_stream)
{
	_data_streams.append(_stream);
}

void NetStreamPack::clear()
{
	for (int i = 0; i < _data_streams.size(); i++)
		delete _data_streams[i];
	for (int i = 0; i < _handles.size(); i++)
		NetClientHandleFactory::instance()->destroy_handle(_handles[i]);
}