//Gilles Cadet (January 2010)

#include "cymo_adaptative_image.h"

#include "cymo_data_stream.h"
#include "cymo_media_manager.h"
#include "cymo_common_image.h"
#include "cymo_media_image.h"
#include "cymo_switch_image.h"

using namespace CYMO;

//AdaptativeImage

AdaptativeImage::AdaptativeImage(const QString &image_type)
{
	_main_image = MediaManager::instance()->create_media_image(image_type);
}

AdaptativeImage::~AdaptativeImage()
{
	MediaManager::instance()->destroy_media_image(_main_image);
	for (int i = 0; i < _media_images.size(); i++)
		MediaManager::instance()->destroy_media_image(_media_images[i]);
}

void AdaptativeImage::add_stream(DataStream *stream, int level_weight, QSize level_size)
{
	if (_main_image->type_name() == "SWITCH") { //add sub stream
		MediaImage *image = MediaManager::instance()->create_media_image("COMMON");
		image->initialise(stream);
		_media_images.append(image);
		add_image_stream(stream, level_weight, level_size);
		if (_media_images.size() == 1) { //init with the first video stream
			reinterpret_cast<SwitchImage *>(_main_image)->switch_media_image(image);
			_current_video_index = 0;
		}
	}
	else if (_main_image->status() == MCS_NONE) { //add unique stream
		_media_images.append(_main_image);
		add_image_stream(stream, level_weight, level_size);
		_current_video_index = 0;
		_main_image->initialise(stream);
	}
}

int AdaptativeImage::get_image_level() const
{
	return _current_video_index;
}

void AdaptativeImage::select_image_level(int index)
{
	if (index != _current_video_index && index >= 0 && index < _media_images.size()) {
		reinterpret_cast<SwitchImage *>(_main_image)->switch_media_image(_media_images[index]);
		_current_video_index = index;
	}
}

MediaImage *AdaptativeImage::main_image()
{
	return _main_image;
}

AdaptativeImageInterface *AdaptativeImage::get_adaptative_image_interface()
{
	return this;
}

AdaptativeSoundInterface *AdaptativeImage::get_adaptative_sound_interface()
{
	return NULL;
}
