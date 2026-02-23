//Gilles Cadet (December 2009)

#ifndef CYMO_GAME_UI_EVENT_H
#define CYMO_GAME_UI_EVENT_H

#include "cymo_graphics.h"

#include "cymo_key_value_list.h"

#include <QEvent>
#include <QString>

namespace CYMO
{
	
	class GameUI;

	//WidgetEvent
	enum CYMO_GRAPHICS_API WidgetEvent
	{
		WE_ACTIVE = QEvent::User,
	};

	//ActiveWidgetEvent
	class CYMO_GRAPHICS_API ActiveWidgetEvent : public QEvent
	{
	public:
		ActiveWidgetEvent(GameUI *game_ui, const QString &widget, const QString &action, const KeyValueList &keys);
		virtual ~ActiveWidgetEvent();

	public:
		const QString &action();
		const KeyValueList &keys() { return _keys; }
		const QString &widget() { return _widget; }

	private:
		const QString _widget;
		const QString _action;
		const KeyValueList _keys;
		bool _bench_started;
		GameUI *_game_ui;
	};

}

#endif //CYMO_GAME_UI_EVENT_H