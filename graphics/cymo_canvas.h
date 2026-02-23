//Gilles Cadet (August 2009)

#ifndef CYMO_CANVAS_H
#define CYMO_CANVAS_H

#include "cymo_graphics.h"
#include "cymo_ogre_dynamic_texture.h"

namespace CYMO
{

	//Canvas
	class CYMO_GRAPHICS_API Canvas
	{
	public:
		int byte_count() const;
		int lock_id() const;
		QSize size() const;

	public:
		//draw on back image in thread A
		QPainter *begin_draw();		
		//copy updated back image region to front image in thread A
		void end_draw(const QRegion *updated_region = NULL, QColor *transparent_color = NULL, QColor *opaque_color = NULL);
		//get access to the front image in thread B
		unsigned char *get_image(QRegion *dirty_region = NULL);
		//release the front image in thread B
		void release_image();
		//cancel the front image in thread B
		void cancel_image();

	private:		
		Canvas(int id, QSize size);
		virtual ~Canvas();

	private:
		int _id;
		volatile int _lock_id;
		volatile int _last_lock_id;
		const QRegion _full_region;
		QMutex _view_mutex;
		QImage _dirty_image;
		QRegion _dirty_region;
		QImage _view_image;
		QPainter *_painter;	
		int _last_draw;

		friend class CanvasManager;
	};

}

#endif //CYMO_CANVAS_H