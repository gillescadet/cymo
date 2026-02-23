//Gilles Cadet (March 2010)

#include "cymo_web_page_delegate.h"

#include "cymo_canvas.h"
#include "cymo_canvas_manager.h"
#include "cymo_media.h"
#include "cymo_media_manager.h"
#include "cymo_media_pool.h"
#include "cymo_world_ui.h"

#include <QCoreApplication>

using namespace CYMO;

//WebPageDelegate

WebPageDelegate::WebPageDelegate(const QString &name, QSize web_page_size) :
_name(name),
_repaint_delay(0.050f),
_web_page_size(web_page_size)
{
	_repaint_time = rand() * _repaint_delay / RAND_MAX;
	_canvas_id = CanvasManager::instance()->create_canvas(_web_page_size);		
	KeyValueList params;
	params.insert("class", "WebPage");
	params.insert("width", qNum(_web_page_size.width()));
	params.insert("height", qNum(_web_page_size.height()));
	WorldUI::instance()->create_widget(_name, params);
}

WebPageDelegate::~WebPageDelegate()
{		
	WorldUI::instance()->destroy_widget(_name);
	CanvasManager::instance()->destroy_canvas(_canvas_id);
}

MediaFrame *WebPageDelegate::get_next_frame()
{
	Canvas *canvas = CanvasManager::instance()->canvas(_canvas_id);
	unsigned char *image = canvas->get_image();
	if (image) {
#if 1
		MediaFrame *frame = MediaManager::instance()->get_global_media_pool()->get_transparent_frame(canvas->size());
#else
		MediaFrame *frame = MediaManager::instance()->get_global_media_pool()->get_frame(canvas->size());
#endif
		memcpy(frame->image(), image, canvas->byte_count());
		canvas->release_image();
		return frame;
	}
	return NULL;
}

void WebPageDelegate::update(float delta_time)
{
	_repaint_time += delta_time;
	if (_repaint_time >= _repaint_delay) {
		_repaint_time = 0;
		KeyValueList params;
		params.insert("canvas_id", qNum(_canvas_id));
		WorldUI::instance()->active_widget(_name, "paint", params);
	}
}

void WebPageDelegate::clear()
{
	WorldUI::instance()->active_widget(_name, "clear");
	Canvas *canvas = CanvasManager::instance()->canvas(_canvas_id);
	canvas->cancel_image();
}

void WebPageDelegate::load_html(const QByteArray &data)
{
	KeyValueList params;
	params.insert("html", data);			
	params.insert("base_url", QCoreApplication::applicationDirPath() + "/media/html/"); //hack: this could be deduced from archive item url
	WorldUI::instance()->active_widget(_name, "load_html", params);
}

void WebPageDelegate::load_url(const QString &url)
{
	WorldUI::instance()->active_widget(_name, "load_url", KeyValueList("url", url));
}