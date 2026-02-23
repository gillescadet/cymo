//Gilles Cadet (December 2009)

#ifndef CYMO_WEB_CONTROLLER_SCREEN_H
#define CYMO_WEB_CONTROLLER_SCREEN_H

#include "cymo_precompiler.h"

#include "cymo_screen.h"

#include <QVector>

namespace CYMO
{

	class Canvas;

	//WebControllerScreen
	class WebControllerScreen : public Screen
	{

		Q_OBJECT	

	public:
		WebControllerScreen(const QString &name, Ogre::Entity *entity, QSize controller_size);
		virtual ~WebControllerScreen();

	public: //overriden from Screen
		void update(float delta_time);
		
	protected: //overriden from QObject
		bool event(QEvent* event);	

	private:
		QSize _size;
		QVector<int> _canvas_ids;
		const float _repaint_delay;
		float _repaint_time;

	};

}

#endif //CYMO_WEB_CONTROLLER_SCREEN_H