//Gilles Cadet (December 2009)

#ifndef CYMO_GAME_LOGIC_H
#define CYMO_GAME_LOGIC_H

//#include "cymo_precompiler.h"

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

namespace CYMO
{

	//GameLogic
	class GameLogic : public QObject
	{
	public:
		GameLogic();
		virtual ~GameLogic();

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
	};

}

#endif //CYMO_GAME_LOGIC_H
