//Gilles Cadet (December 2009)

#ifndef CYMO_GAME_LOGIC_H
#define CYMO_GAME_LOGIC_H

#include "cymo_graphics.h"

#include <QHash>
#include <QObject>
#include <QTime>

class QCloseEvent;
class QFocusEvent;
class QKeyEvent;
class QMouseEvent;
class QMoveEvent;
class QResizeEvent;
class QWheelEvent;

namespace Ogre
{
	class Camera;
}

namespace CYMO
{

	class Event;

	//GameLogic
	class CYMO_GRAPHICS_API GameLogic : public QObject
	{
	public:
		GameLogic();
		virtual ~GameLogic();

	protected:
		virtual void attach_logics() {}
		virtual void detach_logics() {}
		virtual void game_event(Event *event) {}
		virtual bool initialise() = 0;
		virtual void update(Ogre::Camera &camera, float elapsed_time) = 0;		

	protected: //overriden from QObject
		bool event(QEvent *event);	

	protected:		
		virtual void close_event(QCloseEvent *close_event);
		virtual void focus_event(QFocusEvent *focus_event);
		virtual void key_event(QKeyEvent *key_event);
		virtual void move_event(QMoveEvent *move_event);
		virtual void mouse_event(QMouseEvent *mouse_event);
		virtual void resize_event(QResizeEvent *resize_event);
		virtual void wheel_event(QWheelEvent *wheel_event);

	private:
		QString _modifiers_to_string(Qt::KeyboardModifiers modifiers);
		void _prepare_keyboard();

	private:
		QHash<int, QString> _key_names;

		friend class GameEngine;
	};

}

#endif //CYMO_GAME_LOGIC_H
