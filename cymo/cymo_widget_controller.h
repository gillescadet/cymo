//Gilles Cadet (April 2010)

#ifndef CYMO_WIDGET_CONTROLLER_H
#define CYMO_WIDGET_CONTROLLER_H

#include "cymo_precompiler.h"

#include <QObject>

class QWidget;

namespace CYMO
{

	class Canvas;
	
	//WidgetController
	class WidgetController : public QObject
	{
	
		Q_OBJECT

	public:
		WidgetController();
		virtual ~WidgetController();

	public:
		void setup_widget(QWidget *widget);
		void touch();		

	protected:	
		bool event(QEvent *event);
		bool eventFilter(QObject *obj, QEvent *event);

	private:
		void _paint(Canvas *canvas);
		void _set_focus(QWidget *new_focus);		

	private:
		QWidget *_widget;
		QWidget *_last_child_enter;
		bool _dirty;
		bool _focus;
		bool _blink;
	};

}

#endif //CYMO_WIDGET_CONTROLLER_H