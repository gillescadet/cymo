//Gilles Cadet (September 2009)

#include "cymo_media_container.h"

using namespace CYMO;

#define _BIT_MASK(VAL, BIT_COUNT) ((VAL) & ((1<<BIT_COUNT)-1))

//MediaContainerPacketHeader

void MediaContainerPacketHeader::init(MediaContainerPacketType type, int stream_id, int is_key_frame, int start_time, int duration, int byte_count)
{
	_data1 = 
		(_BIT_MASK(stream_id, 3) << 29) |
		(_BIT_MASK(is_key_frame, 1) << 28) |
		_BIT_MASK(start_time, 28);
	_data2 = 
		(_BIT_MASK(type, 2) << 30) |
		(_BIT_MASK(duration, 10) << 20) |
		(_BIT_MASK(byte_count, 20));
}

int MediaContainerPacketHeader::stream_id() const
{
	return _BIT_MASK(_data1 >> 29, 3);
}

int MediaContainerPacketHeader::is_key_frame() const
{
	return _BIT_MASK(_data1 >> 28, 1);
}

int MediaContainerPacketHeader::start_time() const
{
	return _BIT_MASK(_data1, 28);
}

int MediaContainerPacketHeader::type() const
{
	return _BIT_MASK(_data2 >> 30, 2);
}

int MediaContainerPacketHeader::duration() const
{
	return _BIT_MASK(_data2 >> 20, 10);
}

int MediaContainerPacketHeader::byte_count() const
{
	return _BIT_MASK(_data2, 20);
}
	