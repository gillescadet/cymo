//Gilles Cadet (August 2009)

#include "cymo_media.h"

#include "cymo_memory_allocator.h"
#include "cymo_media_pool.h"
#include "cymo_media_manager.h"

using namespace CYMO;

//MediaSound16
MediaSound16::MediaSound16(MediaPool *media_pool, int channel_count, float rate, size_t sample_pos) : MediaSound<short>(media_pool, channel_count, rate, sample_pos)
{
}

MediaSound16::~MediaSound16()
{
}

void MediaSound16::_release()
{
	_media_pool->_release_sound16(this);
}

//MediaSound8
MediaSound8::MediaSound8(MediaPool *media_pool, int channel_count, float rate, size_t sample_pos) : MediaSound<char>(media_pool, channel_count, rate, sample_pos)
{
}

MediaSound8::~MediaSound8()
{
}

void MediaSound8::_release()
{
	_media_pool->_release_sound8(this);
}

//MediaFrame

MediaFrame::MediaFrame(MediaPool *media_pool, const QSize &size, float rate, size_t frame_pos, bool transparent) : 
_media_pool(media_pool),
_image(NULL),
_image_size(size),
_rate(rate),
_frame_pos(frame_pos),
_transparent(transparent)
{
}

MediaFrame::~MediaFrame()
{
	_clear();
}

unsigned char *MediaFrame::image()
{
	if (!_image)
		MediaManager::instance()->get_memory_allocator()->alloc(&_image, _image_size.width() * _image_size.height() * 4);
	return _image;
}

void MediaFrame::_init(const QSize &size, float rate, size_t frame_pos, bool transparent)
{
	Q_ASSERT_X(_image == NULL, "MediaFrame::_init", "_image is not NULL");
	_image_size = size;
	_rate = rate;
	_frame_pos = frame_pos;	
	_transparent = transparent;
}

void MediaFrame::_clear()
{
	if (_image) {
		MediaManager::instance()->get_memory_allocator()->free(_image, _image_size.width() * _image_size.height() * 4);
		_image = NULL;
	}
}

void MediaFrame::_release()
{
	_media_pool->_release_frame(this);
}