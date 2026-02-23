//Gilles Cadet (April 2010)

#include "cymo_widget_controller.h"

#include "cymo_canvas.h"
#include "cymo_canvas_manager.h"
#include "cymo_game_ui_event.h"
#include "cymo_system.h"

#include <QApplication>
#include <QEvent>
#include <QFocusEvent>
#include <QPainter>
#include <QWidget>

//#define CYMO_WIDGET_CONTROL_USE_SPONTANEOUS_EVENT

using namespace CYMO;

//WidgetController

WidgetController::WidgetController() :
_widget(NULL),
_dirty(true),
_focus(false),
_blink(false),
_last_child_enter(NULL)
{	
}

WidgetController::~WidgetController()
{
}

void WidgetController::setup_widget(QWidget *widget)
{
	_widget = widget;	
	_widget->move(0, 0);
	_widget->setAttribute(Qt::WA_DontShowOnScreen);
	_widget->show();
	QObjectList objects = _widget->children();
	for (int i = 0; i < objects.size(); i++) {
		QObject *o = objects[i];
		if (o->isWidgetType())
			o->installEventFilter(this);
	}
	_widget->installEventFilter(this);
}

void WidgetController::_set_focus(QWidget *new_focus)
{
	QWidget *current_focus = _widget->focusWidget();
	if (current_focus != new_focus) {
		if (current_focus)
			QApplication::sendEvent(current_focus, &QFocusEvent(QEvent::FocusOut));
		if (new_focus) {
			new_focus->setFocus();
			QApplication::sendEvent(new_focus, &QFocusEvent(QEvent::FocusIn));
		}
		else
			_widget->setFocus();
	}
}

bool WidgetController::event(QEvent *event)
{
#if 0
	if (event->type() == QEvent::MouseMove ||
		event->type() == QEvent::MouseButtonDblClick || 
		event->type() == QEvent::MouseButtonRelease) {
			QMouseEvent *incoming_event = static_cast<QMouseEvent *>(event);			
			QWidget *child = _widget->childAt(incoming_event->pos());
			if (child != _last_child_enter) {
				QEvent enter_event(QEvent::Enter), leave_event(QEvent::Leave);
				if (_last_child_enter)
					QApplication::sendEvent(_last_child_enter, &leave_event);
				if (child)
					QApplication::sendEvent(child, &enter_event);
				_last_child_enter = child;
			}
	}
#endif
	switch (event->type()) 
	{
	case WE_ACTIVE:
		{
			ActiveWidgetEvent *active_we = static_cast<ActiveWidgetEvent *>(event);
			if (active_we->action() == "paint") {				
				int canvas_id = active_we->keys().value("canvas_id", "-1").toInt();
				Canvas *canvas = CanvasManager::instance()->canvas(canvas_id);
				if (canvas) {
					if (canvas->size() != _widget->size())
						_widget->resize(canvas->size());
					else
						_paint(canvas);
				}
			}
			else
				return QApplication::sendEvent(_widget, event);
		}
		break;	
	case QEvent::FocusIn:
		{
#ifdef CYMO_WIDGET_CONTROL_USE_SPONTANEOUS_EVENT
			QApplication::sendEvent(_widget, &QEvent(QEvent::WindowActivate));
			QApplication::sendEvent(_widget, &QEvent(QEvent::ActivationChange));
			return QApplication::sendEvent(_widget, &QFocusEvent(QEvent::FocusIn));
#else
#if 1
			QEvent enter_event(QEvent::Enter);
			QApplication::sendEvent(_widget, &enter_event);
#endif
			QWidget *current_focus = _widget->focusWidget();
			if (current_focus)
				QApplication::sendEvent(current_focus, &QFocusEvent(QEvent::FocusIn));
			else
				_widget->setFocus();
			_focus = true;
			_dirty = true;
			return QApplication::sendEvent(_widget, &QFocusEvent(QEvent::FocusIn));
#endif
		}
		break;
	case QEvent::FocusOut:
		{
#ifdef CYMO_WIDGET_CONTROL_USE_SPONTANEOUS_EVENT
			return QApplication::sendEvent(_widget, &QFocusEvent(QEvent::FocusOut));
#else
			QWidget *current_focus = _widget->focusWidget();
			if (current_focus)
				QApplication::sendEvent(current_focus, &QFocusEvent(QEvent::FocusOut));
			_focus = false;
			_dirty = true;
			return QApplication::sendEvent(_widget, &QFocusEvent(QEvent::FocusOut));
#endif
		}
		break;	
	case QEvent::MouseButtonPress:
		{
#ifdef CYMO_WIDGET_CONTROL_USE_SPONTANEOUS_EVENT
			QMouseEvent *incoming_event = static_cast<QMouseEvent *>(event);			
			QWidget *child = _widget->childAt(incoming_event->pos());
			if (child) {
				_set_focus(child);
				QPoint child_pos = child->mapFromGlobal(_widget->mapToGlobal(incoming_event->pos()));	
				QMouseEvent new_event(event->type(), child_pos, child_pos, incoming_event->button(), incoming_event->buttons(), incoming_event->modifiers());
				return qt_sendSpontaneousEvent(child, &new_event);
			}
			return qt_sendSpontaneousEvent(_widget, event);
#else
			QMouseEvent *incoming_event = static_cast<QMouseEvent *>(event);			
			QWidget *child = _widget->childAt(incoming_event->pos());
			if (child) {
				_set_focus(child);
				QPoint child_pos = child->mapFromGlobal(_widget->mapToGlobal(incoming_event->pos()));	
				QMouseEvent new_event(event->type(), child_pos, child_pos, incoming_event->button(), incoming_event->buttons(), incoming_event->modifiers());
				QApplication::sendEvent(child, &new_event);
			}
			return QApplication::sendEvent(_widget, incoming_event);
#endif
		}
		break;
	case QEvent::MouseButtonDblClick:
	case QEvent::MouseButtonRelease:
	case QEvent::MouseMove:
		{	
#ifdef CYMO_WIDGET_CONTROL_USE_SPONTANEOUS_EVENT
			QMouseEvent *incoming_event = static_cast<QMouseEvent *>(event);			
			QWidget *child = _widget->focusWidget();
			if (child) {
				QPoint child_pos = child->mapFromGlobal(_widget->mapToGlobal(incoming_event->pos()));	
				QMouseEvent new_event(event->type(), child_pos, child_pos, incoming_event->button(), incoming_event->buttons(), incoming_event->modifiers());
				return qt_sendSpontaneousEvent(child, &new_event);
			}
			return qt_sendSpontaneousEvent(_widget, event);
#else
			QMouseEvent *incoming_event = static_cast<QMouseEvent *>(event);	
#if 1
			if (event->type() == QEvent::MouseMove) {
				QWidget *child = _widget->childAt(incoming_event->pos());
				if (child != _last_child_enter) {										
					if (_last_child_enter) {
						QEvent leave_event(QEvent::Leave);
						QApplication::sendEvent(_last_child_enter, &leave_event);
					}
					if (child) {
						QEvent enter_event(QEvent::Enter);
						QApplication::sendEvent(child, &enter_event);
					}
					_last_child_enter = child;
				}
			}
#endif
#if 1
			QWidget *child = _widget->focusWidget();
			if (child) {
				QPoint child_pos = child->mapFromGlobal(_widget->mapToGlobal(incoming_event->pos()));	
				QMouseEvent new_event(event->type(), child_pos, child_pos, incoming_event->button(), incoming_event->buttons(), incoming_event->modifiers());
				QApplication::sendEvent(child, &new_event);
			}
#endif
			return QApplication::sendEvent(_widget, incoming_event);
#endif
		}
		break;
	case QEvent::KeyPress:
	case QEvent::KeyRelease:
		{
#ifdef CYMO_WIDGET_CONTROL_USE_SPONTANEOUS_EVENT
			QWidget *child = _widget->focusWidget();
			if (child)
				return qt_sendSpontaneousEvent(child, event);
			return qt_sendSpontaneousEvent(_widget, event);
#else
			QWidget *child = _widget->focusWidget();
			if (child)
				QApplication::sendEvent(child, event);
			return QApplication::sendEvent(_widget, event);
#endif
		}
		break;
	case QEvent::Wheel:
		{			
#ifdef CYMO_WIDGET_CONTROL_USE_SPONTANEOUS_EVENT
			return qt_sendSpontaneousEvent(_widget, event);
#else
			QWheelEvent *incoming_event = static_cast<QWheelEvent *>(event);			
#if 1
			QWidget *child = _widget->focusWidget();
			if (child) {
				QPoint child_pos = child->mapFromGlobal(_widget->mapToGlobal(incoming_event->pos()));	
				QWheelEvent new_event(child_pos, incoming_event->delta(), incoming_event->buttons(), incoming_event->modifiers());
				QApplication::sendEvent(child, &new_event);
			}
#endif
			return QApplication::sendEvent(_widget, incoming_event);
#endif
		}
		break;
	default:
		return QApplication::sendEvent(_widget, event);
	}
	return QObject::event(event);
}

bool WidgetController::eventFilter(QObject *obj, QEvent *event)
{
	switch (event->type()) 
	{
	case QEvent::Paint:
	case QEvent::CursorChange:
	case QEvent::Enter:
	case QEvent::Leave:
	case QEvent::KeyPress:
	case QEvent::KeyRelease:
	case QEvent::HoverEnter:
	case QEvent::HoverLeave:
	case QEvent::HoverMove:
	case QEvent::MouseButtonPress:
	case QEvent::MouseButtonRelease:
	case QEvent::MouseButtonDblClick:
	case QEvent::MouseMove:			
	case QEvent::Timer:
	case QEvent::Wheel:	
		_dirty = true;
		break;
	}
	if (event->type() < QEvent::User)
		return QObject::event(event);
	return false;
}

void WidgetController::_paint(Canvas *canvas)
{
#if 1
	if (!_dirty)
		return;	
#endif
	QPainter *painter = canvas->begin_draw();
#if 1
#if 0
	if (canvas->size().width() != _widget->size().width() || canvas->size().height() != _widget->size().height()) {
		const float sx = (float)canvas->size().width() / _widget->size().width();
		const float sy = (float)canvas->size().height() / _widget->size().height();
		painter->setTransform(QTransform::fromScale(sx, sy));
	}
#else
	Q_ASSERT_X(canvas->size() == _widget->size(), "WidgetController::_paint", "bad widget size");
#endif
	//rendering options
	painter->setRenderHint(QPainter::Antialiasing, true);
	painter->setRenderHint(QPainter::TextAntialiasing, true);
	painter->setCompositionMode(QPainter::CompositionMode_Source);
	//transparent background
	painter->fillRect(QRect(QPoint(), canvas->size()), QColor(0, 0, 0, 0));
	if (_focus) {
		//round rect
		painter->setBrush(QColor(0, 0, 0, 0));
		QPen p;
		p.setColor(_blink ? Qt::red : Qt::black);
		_blink = !_blink;
		p.setWidth(5);
		painter->setPen(p);
		painter->drawRoundedRect(QRect(2, 2, _widget->size().width()-4, _widget->size().height()-4), 8, 8);
	}	
	_widget->render(painter, QPoint(), QRegion(), QWidget::RenderFlags(QWidget::DrawChildren));
#endif
	_dirty = false;
	canvas->end_draw();
}

void WidgetController::touch()
{
	_dirty = true;
}