//Gilles Cadet (April 2010)

#ifndef CYMO_WIDGET_SCREEN_H
#define CYMO_WIDGET_SCREEN_H

#include "cymo_precompiler.h"

#include "cymo_screen.h"

#include <QVector>
#include <QPoint>

namespace CYMO
{

	class Canvas;

	//WidgetScreen
	class WidgetScreen : public Screen
	{

		Q_OBJECT	

	public:
		WidgetScreen(const QString &name, Ogre::Entity *entity, QSize size);
		virtual ~WidgetScreen();

	public: //overriden from Screen
		void hide();		
		void show();
		void update(float delta_time);

	public:
		void show_immediatly();
		
	protected: //overriden from QObject
		bool event(QEvent* event);	

	private:
		QSize _size;
		int _canvas_id;
		const float _repaint_delay;
		float _repaint_time;
		QPoint _last_point;
		bool _show_queried;

	};

}

#endif //CYMO_WIDGET_SCREEN_H