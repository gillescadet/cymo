//Gilles Cadet (August 2009)

#include "cymo_web_screen.h"

#include "cymo_canvas.h"
#include "cymo_canvas_manager.h"
#include "cymo_float_event.h"
#include "cymo_key_value_list.h"
#include "cymo_ogre_hit_point.h"
#include "cymo_world.h"
#include "cymo_world_ui.h"

using namespace CYMO;

int WebScreen::_web_screen_id = 0;

//WebScreen
WebScreen::WebScreen(const QString &name, Ogre::Entity *entity, QSize web_size) : Screen(name, entity),
_size(web_size),
_repaint_delay(0.050f),
_zoom_fator(1.0f)
{	
	_repaint_time = rand() * _repaint_delay / RAND_MAX;
	_canvas_id = CanvasManager::instance()->create_canvas(web_size);
	_web_page = "web_screen#" + qNum(_web_screen_id++);
	KeyValueList params;
	params.insert("class", "WebPage");
	params.insert("width", qNum(web_size.width()));
	params.insert("height", qNum(web_size.height()));	
	WorldUI::instance()->create_widget(_web_page, params);
}

WebScreen::~WebScreen()
{		
	WorldUI::instance()->destroy_widget(_web_page);
	CanvasManager::instance()->destroy_canvas(_canvas_id);
}

void WebScreen::set_url(const QString &url)
{
	WorldUI::instance()->active_widget(_web_page, "load_url", KeyValueList("url", url));
	WorldUI::instance()->active_widget(_web_page, "set_transparent", KeyValueList("transparent", "0"));
}

bool WebScreen::event(QEvent *event)
{
#if 1
	switch (event->type()) {
		case QEvent::FocusIn:
			{
				QFocusEvent *new_event = new QFocusEvent(event->type());
				WorldUI::instance()->post_event(_web_page, new_event);
				break;
			}
		case QEvent::FocusOut: 
			{
				QFocusEvent *new_event = new QFocusEvent(event->type());
				WorldUI::instance()->post_event(_web_page, new_event);
				break;
			}
		case QEvent::Enter:
		case QEvent::Leave:
			{
				QEvent *new_event = new QEvent(event->type());
				WorldUI::instance()->post_event(_web_page, new_event);
				break;
			}
		case QEvent::KeyPress: 
		case QEvent::KeyRelease: 
			{
				QKeyEvent *kev = (QKeyEvent *)event;
				QKeyEvent *new_event = new QKeyEvent(event->type(), kev->key(), kev->modifiers(), kev->text());
				WorldUI::instance()->post_event(_web_page, new_event);
				break;
			}
		case QEvent::MouseButtonPress:
		case QEvent::MouseButtonRelease:		
		case QEvent::MouseButtonDblClick:
		case QEvent::MouseMove:
			{
				QMouseEvent *in_event = (QMouseEvent *)event;
				OgreHitPoint hit_point = World::instance()->_get_hit_point(in_event->pos(), entity());
				if (hit_point.has_impact())
					_last_point = QPoint(hit_point.tex_coords[0] * _size.width(), hit_point.tex_coords[1] * _size.height());
				QMouseEvent *new_event = new QMouseEvent(event->type(), _last_point, _last_point, in_event->button(), in_event->buttons(), 0);
				WorldUI::instance()->post_event(_web_page, new_event);
				break;
			}
		case QEvent::Wheel:
			{
				QWheelEvent *in_event = (QWheelEvent *)event;
				OgreHitPoint hit_point = World::instance()->_get_hit_point(in_event->pos(), entity());
				if (hit_point.has_impact())
					_last_point = QPoint(hit_point.tex_coords[0] * _size.width(), hit_point.tex_coords[1] * _size.height());
				QWheelEvent *new_event = new QWheelEvent(_last_point, in_event->delta(), in_event->buttons(), 0, in_event->orientation());
				WorldUI::instance()->post_event(_web_page, new_event);
				break;
			}
		default:
			return QObject::event(event);
	}
	event->accept();
#endif
	return true;
}

void WebScreen::update(float delta_time)
{
	_repaint_time += delta_time;
	if (_repaint_time >= _repaint_delay) {
		_repaint_time = 0;
		KeyValueList params;
		params.insert("canvas_id", qNum(_canvas_id));
		WorldUI::instance()->active_widget(_web_page, "paint", params);
	}
	Canvas *canvas = CanvasManager::instance()->canvas(_canvas_id);
	unsigned char *image = canvas->get_image();
	if (image) {
		OgreDynamicTexture *texture = select_texture(_size, false);
		texture->update(image);
		canvas->release_image();
	}
}
