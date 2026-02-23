//Gilles Cadet (January 2010)

#ifndef CYMO_COMMON_IMAGE_H
#define CYMO_COMMON_IMAGE_H

#include "cymo_core.h"

#include "cymo_media_image.h"

#include <QSize>

namespace CYMO
{

	class DataStream;
	class MediaFrame;

	//CommonImage
	class CYMO_CORE_API CommonImage : public MediaImage
	{
	public: //overriden from MediaImage
		MediaFrame *get_frame();		
		QSize image_size();
		void initialise(DataStream *stream);
		void load();
		bool process_load(MediaPool *pool);
		void release_frame(MediaFrame *frame);
		void unload();

	protected:
		CommonImage(const QString &image_type);
		virtual ~CommonImage();

	private:
		DataStream *_stream;
		QByteArray _image;
		QSize _image_size;
		int _timer_id;
		MediaFrame *_frame;

		friend class MediaManager;
	};

}

#endif //CYMO_COMMON_IMAGE_H