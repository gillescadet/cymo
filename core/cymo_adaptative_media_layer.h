//Gilles Cadet (January 2010)

#ifndef CYMO_ADAPTATIVE_MEDIA_LAYER_H
#define CYMO_ADAPTATIVE_MEDIA_LAYER_H

#include "cymo_core.h"

#include <QSize>

namespace CYMO
{
	
	//AdaptativeImageInterface
	class AdaptativeImageInterface
	{
	public:
		virtual int get_image_level_count() const = 0;
		virtual int get_image_level() const = 0;
		virtual QSize get_image_level_size(int level) const = 0;
		virtual int get_image_level_weight(int level) const = 0;
		virtual void select_image_level(int level) = 0;
	};

	//AdaptativeSoundInterface
	class AdaptativeSoundInterface
	{
	public:
		virtual int get_sound_level_count() const = 0;
		virtual int get_sound_level() const = 0;
		virtual int get_sound_level_weight(int level) const = 0;
		virtual void select_sound_level(int level) = 0;
	};

	//AdaptativeMediaLayer
	class CYMO_CORE_API AdaptativeMediaLayer
	{
	public:		
		virtual AdaptativeImageInterface *get_adaptative_image_interface() = 0;
		virtual AdaptativeSoundInterface *get_adaptative_sound_interface() = 0;
	};
}

#endif //CYMO_ADAPTATIVE_MEDIA_LAYER_H