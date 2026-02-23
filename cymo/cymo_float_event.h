//Gilles Cadet (August 2009)

#ifndef CYMO_FLOAT_EVENT_H
#define CYMO_FLOAT_EVENT_H

#include "cymo_precompiler.h"

#include <QMouseEvent>
#include <QWHeelEvent>

namespace CYMO
{
	//MouseFloatEvent
	class MouseFloatEvent : public QMouseEvent
	{

	public:
		MouseFloatEvent(QMouseEvent *event, QPointF posF, QEvent::Type type = QEvent::None) : 
		  QMouseEvent(type == QEvent::None ? event->type() : type, event->pos(), event->globalPos(), event->button(), event->buttons(), event->modifiers()),
			  _posF(posF)
		  {
		  }

	public:
		QPointF posF() { return _posF; }

	private:
		QPointF _posF;

	};

	//WheelFloatEvent
	class WheelFloatEvent : public QWheelEvent
	{

	public:
		WheelFloatEvent(QWheelEvent *event, QPointF posF) : 
		  QWheelEvent(event->pos(), event->delta(), event->buttons(), event->modifiers()),
			  _posF(posF)
		  {
		  }

	public:
		QPointF posF() { return _posF; }

	private:
		QPointF _posF;

	};
}

#endif //CYMO_FLOAT_EVENT_H