//Gilles Cadet (January 2010)

#include "cymo_switch_image.h"

#include "cymo_media.h"

using namespace CYMO;

//SwitchImage

SwitchImage::SwitchImage(const QString &image_type) : MediaImage(image_type)
{
	_media_images[0] = NULL;
	_media_images[1] = NULL;
	_media_images[2] = NULL;
}

SwitchImage::~SwitchImage()
{
	for (int i = 0; i < 3; i++) {
		if (_media_images[i])
			_media_images[i]->unload();
	}
}

QSize SwitchImage::image_size()
{
	if (_media_images[0])
		return _media_images[0]->image_size();
	return QSize();
}

MediaFrame *SwitchImage::get_frame()
{
	if (status() != MIS_LOADED)
		return NULL;	
	if (_media_images[1]) { //made transition with next media_image
		if (_media_images[1]->status() == MIS_LOADED) {
			if (_media_images[0])
				_media_images[0]->unload();
			_media_images[0] = _media_images[1];
			_media_images[1] = NULL;	
		}
	}
	else if (_media_images[2]) { //move waiting media_image to next media_image place
		_media_images[1] = _media_images[2];
		_media_images[2] = NULL;
		_media_images[1]->load();
	}
	if (_media_images[0])
		return _media_images[0]->get_frame();
	return NULL;
}
	
void SwitchImage::release_frame(MediaFrame *frame)
{
	frame->_release();
}
		
void SwitchImage::initialise(DataStream *stream)
{
	Q_ASSERT_X(false, "SwitchImage::initialise", "not supported");
}

void SwitchImage::load()
{
	_force_switch();
	if (_media_images[0])
		_media_images[0]->load();
}

bool SwitchImage::process_load(MediaPool *pool)
{
	Q_ASSERT_X(false, "SwitchImage::process_load", "not supported");
	return false;
}

void SwitchImage::unload()
{
	_force_switch();
	if (_media_images[0])
		_media_images[0]->unload();
}

MediaImageStatus SwitchImage::status() const
{
	if (_media_images[0])
		return _media_images[0]->status();
	return MIS_NONE;
}

void SwitchImage::_force_switch()
{
	if (_media_images[2]) { //move waiting media_image to current media_image
		if (_media_images[0])
			_media_images[0]->unload();
		_media_images[0] = _media_images[2];
		_media_images[2] = NULL;
		if (_media_images[1]) { //remove obsolete next media_image
			_media_images[1]->unload();
			_media_images[1] = NULL;
		}
	}
	else if (_media_images[1]) { //move next media_image to current media_image
		if (_media_images[0])
			_media_images[0]->unload();
		_media_images[0] = _media_images[1];
		_media_images[1] = NULL;
	}
}

void SwitchImage::switch_media_image(MediaImage *media_image)
{
	Q_ASSERT_X(!(media_image->status() & DEAD_STATUS), "SwitchImage::_switch_media_image", "media_image must not be dead");
	if (media_image == _media_images[2]) //nothing to do
		return;
	if (_media_images[2]) { //cancel media_images[2]
		_media_images[2]->unload();
		_media_images[2] = NULL;
	}
	if (media_image == _media_images[1]) //same as pending transition: nothing to do
		return;
	if (media_image == _media_images[0]) { //same as current image
		if (_media_images[1]) { //cancel pending transition
			_media_images[1]->unload();
			_media_images[1] = NULL;
		}		
		return;
	}	
	_media_images[2] = media_image;
}