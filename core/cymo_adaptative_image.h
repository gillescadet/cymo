//Gilles Cadet (January 2010)

#include "cymo_core.h"

#ifndef CYMO_ADAPTATIVE_IMAGE_H
#define CYMO_ADAPTATIVE_IMAGE_H

#include "cymo_adaptative_media_streams.h"

#include <QVector>

namespace CYMO
{

	class DataStream;
	class MediaImage;

	//AdaptativeImage
	class CYMO_CORE_API AdaptativeImage : public AdaptativeMediaLayer, public AdaptativeImageStreams
	{
	public:
		AdaptativeImage(const QString &image_type);
		virtual ~AdaptativeImage();

	public:
		void add_stream(DataStream *stream, int level_weight, QSize level_size);
		MediaImage *main_image();

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface();
		AdaptativeSoundInterface *get_adaptative_sound_interface();

	public: //overriden from AdaptativeImageStreams
		int get_image_level() const;
		void select_image_level(int level);

	private:
		int _current_video_index;
		MediaImage *_main_image;
		QVector<MediaImage *> _media_images;
	};

}

#endif //CYMO_ADAPTATIVE_IMAGE_H