//Gilles Cadet (October 2009)

#include "cymo_canvas.h"
#include "cymo_debug.h"
#include "cymo_system.h"

#include <QPainter>

//#define DEBUG_CYMO_CANVAS

using namespace CYMO;

//Canvas

Canvas::Canvas(int id, QSize size) :
_id(id),
_full_region(0, 0, size.width(), size.height()),
_dirty_image(size, QImage::Format_ARGB32),
_view_image(size, QImage::Format_ARGB32),
_last_lock_id(0),
_lock_id(0),
_painter(NULL),
_last_draw(0)
{
}

Canvas::~Canvas()
{
	if (_painter)
		delete _painter;
}

QPainter *Canvas::begin_draw()
{
	if (!_painter)
		_painter = new QPainter();
	_painter->begin(&_dirty_image);
	return _painter;	
}

#if 0

void Canvas::end_draw(const QRegion *updated_region, QColor *transparent_color, QColor *opaque_color)
{
	_painter->end();
	if (!updated_region)
		updated_region = &_full_region;
	_last_draw = sys->elapsed_time();
	//dirty check
	if (!updated_region->numRects()) 
		return;
	//copy clean parts to view image
	{
#ifdef DEBUG_CYMO_CANVAS
		const int t0 = sys->elapsed_time();
		int pixel_count = 0;
#endif
		bool compute_alpha = false;
		int min_alpha[3], coef_alpha[3], offset_alpha[3];
		unsigned char tr[3], op[3];
		if (transparent_color && opaque_color) {
			tr[0] = transparent_color->red();
			tr[1] = transparent_color->green();
			tr[2] = transparent_color->blue();
			op[0] = opaque_color->red();
			op[1] = opaque_color->green();
			op[2] = opaque_color->blue();
			for (int i = 0; i < 3; i++) {
				min_alpha[i] = __min(tr[i], op[i]);
				const int max = __max(tr[i], op[i]);
				const int delta = max - min_alpha[i];
				if (delta > 0)
					coef_alpha[i] = (255 + (delta - 1)) / delta;
				else 
					coef_alpha[i] = 0;
				coef_alpha[i] = max == tr[i] ? -1 : 1;
				offset_alpha[i] = max == tr[i] ? 255 : 0;
			}
			compute_alpha = true;
		}
		QMutexLocker locker(&_view_mutex);
		const int pixel_size = _dirty_image.depth() >> 3;
		QVector<QRect> rects = updated_region->rects();	
		for (int i = 0; i < rects.size(); i++) {
			const QRect &r = rects[i];
#ifdef DEBUG_CYMO_CANVAS
			pixel_count += r.width() * r.height();
#endif
			for (int y = r.top(); y <= r.bottom(); y++) {
				const unsigned char *src = _dirty_image.scanLine(y) + r.left() * pixel_size;
				unsigned char *dst = _view_image.scanLine(y) + r.left() * pixel_size;
				if (compute_alpha) {
					for (int x = 0; x < r.width(); ++x) {
#if 0
						dst[0] = src[0];
						dst[1] = src[1];
						dst[2] = src[2];
#else
						dst[0] = op[0];
						dst[1] = op[1];
						dst[2] = op[2];
#endif
						dst[3] = 
							(__min((src[0] - min_alpha[0]) * coef_alpha[0] + offset_alpha[0], 255) + 
							__min((src[1] - min_alpha[1]) * coef_alpha[1] + offset_alpha[1], 255) + 
							__min((src[2] - min_alpha[2]) * coef_alpha[2] + offset_alpha[2], 255)) / 3;
						dst += pixel_size;
						src += pixel_size;
					}
				}
				else
					memcpy(dst, src, r.width() * pixel_size);
#ifdef DEBUG_CYMO_CANVAS				
				if (y == r.top() || y == r.bottom()) {
					for (int x = r.left(); x <= r.right(); x++) {
						dst[0] = 255;
						dst[1] = 0;
						dst[2] = 0;
						dst += pixel_size;
					}
				}
				else {
					dst[0] = 255;
					dst[1] = 0;
					dst[2] = 0;
					dst += pixel_size;
					for (int x = r.left() + 1; x < r.right(); x++) {
						dst[1] = 255;
						dst += pixel_size;
					}
					dst[0] = 255;
					dst[1] = 0;
					dst[2] = 0;
				}
#endif
			}
		}
#ifdef DEBUG_CYMO_CANVAS
		const int delay = sys->elapsed_time()  - t0;
		Debug::instance()->trace("Canvas #" + qNum(_id) + ": " + 
			qNum(pixel_count) + "px with " + qNum(rects.size()) + " r " + " in " + qNum(delay) + " ms");
#endif

		_dirty_region += *updated_region;
		_lock_id++;	
	}
}

#else

void Canvas::end_draw(const QRegion *updated_region, QColor *transparent_color, QColor *opaque_color)
{
	_painter->end();
	if (!updated_region)
		updated_region = &_full_region;
	_last_draw = sys->elapsed_time();
	//dirty check
	if (!updated_region->numRects()) 
		return;
	//copy clean parts to view image
	{
#ifdef DEBUG_CYMO_CANVAS
		const int t0 = sys->elapsed_time();
		int pixel_count = 0;
#endif
		bool compute_alpha = false;
		compute_alpha = transparent_color && opaque_color;
		QMutexLocker locker(&_view_mutex);
		const int pixel_size = _dirty_image.depth() >> 3;
		QVector<QRect> rects = updated_region->rects();	
		for (int i = 0; i < rects.size(); i++) {
			const QRect &r = rects[i];
#ifdef DEBUG_CYMO_CANVAS
			pixel_count += r.width() * r.height();
#endif
			for (int y = r.top(); y <= r.bottom(); y++) {
				const unsigned char *src = _dirty_image.scanLine(y) + r.left() * pixel_size;
				unsigned char *dst = _view_image.scanLine(y) + r.left() * pixel_size;
				if (compute_alpha) {					
					for (int x = 0; x < r.width(); ++x) {
						const int c = (src[2] << 4) | (src[1] >> 4);
						dst[0] = ((c >> 0) & 0xF) << 4;
						dst[1] = ((c >> 4) & 0xF) << 4;
						dst[2] = ((c >> 8) & 0xF) << 4;
						dst[3] = src[0];
						dst += pixel_size;
						src += pixel_size;
					}
				}
				else
					memcpy(dst, src, r.width() * pixel_size);
#ifdef DEBUG_CYMO_CANVAS				
				if (y == r.top() || y == r.bottom()) {
					for (int x = r.left(); x <= r.right(); x++) {
						dst[0] = 255;
						dst[1] = 0;
						dst[2] = 0;
						dst += pixel_size;
					}
				}
				else {
					dst[0] = 255;
					dst[1] = 0;
					dst[2] = 0;
					dst += pixel_size;
					for (int x = r.left() + 1; x < r.right(); x++) {
						dst[1] = 255;
						dst += pixel_size;
					}
					dst[0] = 255;
					dst[1] = 0;
					dst[2] = 0;
				}
#endif
			}
		}
#ifdef DEBUG_CYMO_CANVAS
		const int delay = sys->elapsed_time()  - t0;
		Debug::instance()->trace("Canvas #" + qNum(_id) + ": " + 
			qNum(pixel_count) + "px with " + qNum(rects.size()) + " r " + " in " + qNum(delay) + " ms");
#endif

		_dirty_region += *updated_region;
		_lock_id++;	
	}
}

#endif

unsigned char *Canvas::get_image(QRegion *dirty_region)
{
	//Check for a new image
	if (_lock_id == _last_lock_id) 
		return NULL;
	//Lock the view image
	_view_mutex.lock();
	if (dirty_region)
		*dirty_region = _dirty_region;	
	return _view_image.bits();
}

void Canvas::release_image()
{
	//Unlock the view image
	_dirty_region = QRegion();
	_last_lock_id = _lock_id;
	_view_mutex.unlock();
}

QSize Canvas::size() const
{
	return _view_image.size();
}

int Canvas::byte_count() const
{
	return _view_image.byteCount();
}

void Canvas::cancel_image()
{
	//reset
	QMutexLocker locker(&_view_mutex);
	_dirty_region = QRegion();
	_last_lock_id = _lock_id;
}