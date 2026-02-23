//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
//OGRE_BEGIN

#include "cymo_widget_screen.h"

#include "cymo_canvas.h"
#include "cymo_canvas_manager.h"
#include "cymo_float_event.h"
#include "cymo_key_value_list.h"
#include "cymo_ogre_hit_point.h"
#include "cymo_world_ui.h"
#include "cymo_world.h"

using namespace CYMO;

//MessengerScreen
WidgetScreen::WidgetScreen(const QString &name, Ogre::Entity *entity, QSize size) : Screen(name, entity),
_size(size),
_repaint_delay(0.050f),
_show_queried(false)
{	
	_repaint_time = rand() * _repaint_delay / RAND_MAX;
	_canvas_id = CanvasManager::instance()->create_canvas(_size);
}

WidgetScreen::~WidgetScreen()
{		
	CanvasManager::instance()->destroy_canvas(_canvas_id);
}

bool WidgetScreen::event(QEvent *event)
{
	if (!is_visible())
		return false;
	switch (event->type()) {
		case QEvent::FocusIn:
			{
				QFocusEvent *new_event = new QFocusEvent(event->type());
				WorldUI::instance()->post_event(name(), new_event);
				break;
			}
		case QEvent::FocusOut: 
			hide();
			break;
		case QEvent::Enter:
		case QEvent::Leave:
			{
				QEvent *new_event = new QEvent(event->type());
				WorldUI::instance()->post_event(name(), new_event);
				break;
			}
		case QEvent::KeyPress: 
		case QEvent::KeyRelease: 
			{
				QKeyEvent *kev = (QKeyEvent *)event;
				QKeyEvent *new_event = new QKeyEvent(event->type(), kev->key(), kev->modifiers(), kev->text());
				WorldUI::instance()->post_event(name(), new_event);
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
				WorldUI::instance()->post_event(name(), new_event);
				break;
			}
		case QEvent::Wheel:
			{
				QWheelEvent *in_event = (QWheelEvent *)event;
				OgreHitPoint hit_point = World::instance()->_get_hit_point(in_event->pos(), entity());
				if (hit_point.has_impact())
					_last_point = QPoint(hit_point.tex_coords[0] * _size.width(), hit_point.tex_coords[1] * _size.height());
				QWheelEvent *new_event = new QWheelEvent(_last_point, in_event->delta(), in_event->buttons(), 0, in_event->orientation());
				WorldUI::instance()->post_event(name(), new_event);
				break;
			}
		default:
			return QObject::event(event);
	}
	event->accept();
	return true;
}

void WidgetScreen::update(float delta_time)
{
	if (!is_visible() && !_show_queried)
		return;
	_repaint_time += delta_time;
	if (_repaint_time >= _repaint_delay) {
		_repaint_time = 0;
		WorldUI::instance()->active_widget(name(), "paint", KeyValueList("canvas_id", qNum(_canvas_id)));
	}
	Canvas *canvas = CanvasManager::instance()->canvas(_canvas_id);
	if (canvas) {
		unsigned char *image = canvas->get_image();
		if (image) {
			OgreDynamicTexture *texture = select_texture(canvas->size(), true);
			texture->update(image);
			canvas->release_image();
			if (_show_queried) {
				entity()->setVisible(true);
				_show_queried = false;
			}
		}
	}
}

void WidgetScreen::hide()
{
	entity()->setVisible(false);
	_show_queried = false;
	Canvas *canvas = CanvasManager::instance()->canvas(_canvas_id);
	if (canvas)
		canvas->cancel_image();
}

void WidgetScreen::show()
{
	_show_queried = true;
	//_entity->setVisible(true);
}

void WidgetScreen::show_immediatly()
{
	entity()->setVisible(true);
	_show_queried = false;
}