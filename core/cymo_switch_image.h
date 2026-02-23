//Gilles Cadet (January 2010)

#ifndef CYMO_SWITCH_IMAGE_H
#define CYMO_SWITCH_IMAGE_H

#include "cymo_media_image.h"

namespace CYMO
{

	class DataStream;
	class MediaFrame;

	//SwitchImage
	class CYMO_CORE_API SwitchImage : public MediaImage
	{
	public: //overriden from MediaImage
		MediaFrame *get_frame();		
		QSize image_size();
		void initialise(DataStream *stream);
		void load();
		bool process_load(MediaPool *pool);
		void release_frame(MediaFrame *frame);
		void unload();
		MediaImageStatus status() const;

	public:
		void switch_media_image(MediaImage *media_image);

	protected:
		SwitchImage(const QString &image_type);
		virtual ~SwitchImage();

	protected: //overriden from MediaImage
		bool is_schedulable() const { return false; }

	private:
		void _force_switch();

	private:
		MediaImage *_media_images[3];

		friend class MediaManager;
	};

}

#endif //CYMO_SWITCH_IMAGE_H