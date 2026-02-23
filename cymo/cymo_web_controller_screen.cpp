//Gilles Cadet (August 2009)

#include "cymo_web_controller_screen.h"

#include "cymo_canvas.h"
#include "cymo_canvas_manager.h"
#include "cymo_float_event.h"
#include "cymo_key_value_list.h"
#include "cymo_world_ui.h"
#include "cymo_world.h"

using namespace CYMO;

//WebControllerScreen
WebControllerScreen::WebControllerScreen(const QString &name, Ogre::Entity *entity, QSize controller_size) : Screen(name, entity),
_size(controller_size),
_repaint_delay(0.050f)
{	
	_repaint_time = rand() * _repaint_delay / RAND_MAX;
	_canvas_ids.append(CanvasManager::instance()->create_canvas(_size));
	_canvas_ids.append(CanvasManager::instance()->create_canvas(QSize(controller_size.width() * 0.50, controller_size.height() * 0.50)));	
	_canvas_ids.append(CanvasManager::instance()->create_canvas(QSize(controller_size.width() * 0.25, controller_size.height() * 0.25)));	
}

WebControllerScreen::~WebControllerScreen()
{		
	for (int i = 0; i < _canvas_ids.size(); i++)
		CanvasManager::instance()->destroy_canvas(_canvas_ids[i]);
}

bool WebControllerScreen::event(QEvent *event)
{
#if 1
	switch (event->type()) {
		case QEvent::FocusIn:
		case QEvent::FocusOut: 
			{
				QFocusEvent *new_event = new QFocusEvent(event->type());
				WorldUI::instance()->post_event("web_page_controller", new_event);
				break;
			}
		case QEvent::Enter:
		case QEvent::Leave:
			{
				QEvent *new_event = new QEvent(event->type());
				WorldUI::instance()->post_event("web_page_controller", new_event);
				break;
			}
		case QEvent::KeyPress: 
		case QEvent::KeyRelease: 
			{
				QKeyEvent *kev = (QKeyEvent *)event;
				QKeyEvent *new_event = new QKeyEvent(event->type(), kev->key(), kev->modifiers(), kev->text());
				WorldUI::instance()->post_event("web_page_controller", new_event);
				break;
			}
		case QEvent::MouseButtonPress:
		case QEvent::MouseButtonRelease:		
		case QEvent::MouseButtonDblClick:
		case QEvent::MouseMove:
			{
				MouseFloatEvent *fev = (MouseFloatEvent *)event;
				QPoint new_pos(_size.width() * fev->posF().x(), _size.height() * fev->posF().y());
				QMouseEvent *new_event = new QMouseEvent(event->type(), new_pos, new_pos, fev->button(), fev->buttons(), 0);
				WorldUI::instance()->post_event("web_page_controller", new_event);
				break;
			}
		case QEvent::Wheel:
			{
				WheelFloatEvent *fev = (WheelFloatEvent *)event;
				QPoint new_pos(_size.width() * fev->posF().x(), _size.height() * fev->posF().y());
				QWheelEvent *new_event = new QWheelEvent(new_pos, fev->delta(), fev->buttons(), 0, fev->orientation());
				WorldUI::instance()->post_event("web_page_controller", new_event);
				break;
			}
		default:
			return QObject::event(event);
	}
	event->accept();
#endif
	return true;
}

void WebControllerScreen::update(float delta_time)
{
	_repaint_time += delta_time;
	if (_repaint_time >= _repaint_delay) {
		_repaint_time = 0;
		KeyValueList params;
		if (World::instance()->_get_eye_distance(entity()) < 5)
			params.insert("canvas_id", qNum(_canvas_ids[0]));
		else if (World::instance()->_get_eye_distance(entity()) < 10)
			params.insert("canvas_id", qNum(_canvas_ids[1]));
		else 
			params.insert("canvas_id", qNum(_canvas_ids[2]));
		WorldUI::instance()->active_widget("web_page_controller", "paint", params);
	}
	Canvas *canvas = CanvasManager::instance()->get_most_recently_used(_canvas_ids);
	if (canvas) {
		unsigned char *image = canvas->get_image();
		if (image) {
			OgreDynamicTexture *texture = select_texture(canvas->size(), true);
			texture->update(image);
			canvas->release_image();
		}
	}
}
