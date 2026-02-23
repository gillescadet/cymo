//Gilles Cadet (September 2009)

#include "cymo_ogg_container.h"
#include "cymo_ogg_container_private.h"
#include "cymo_data_stream.h"


using namespace CYMO;

//OggContainer

OggContainer::OggContainer() : 
_initialized(false),
_data_stream(NULL),
_duration(-1.0f)
{
}

OggContainer::~OggContainer()
{
	if (_data_stream) 
		_data_stream->close();
}

int OggContainer::duration()
{
	return 0;
}

bool OggContainer::initialise(DataStream *data_stream)
{
	Q_ASSERT_X(data_stream, "OggContainer::initialise", "NULL data stream");
	if (_initialized) return true;
	if (!data_stream->open()) return false;
	return _initialized;
}

void *OggContainer::get_packet(int stream_id, int rank)
{
	return NULL;
}

int OggContainer::get_packet_rank(int stream_id, float t)
{
	return 0;
}
