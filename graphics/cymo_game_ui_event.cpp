//Gilles Cadet (December 2009)

#include "cymo_game_ui_event.h"

#include "cymo_game_ui.h"

using namespace CYMO;

//ActiveWidgetEvent		
ActiveWidgetEvent::ActiveWidgetEvent(GameUI *game_ui, const QString &widget, const QString &action, const KeyValueList &keys) : QEvent((QEvent::Type)WE_ACTIVE),
_game_ui(game_ui),
_widget(widget),
_action(action),
_keys(keys),
_bench_started(false)
{
}

ActiveWidgetEvent::~ActiveWidgetEvent()
{
	if (_bench_started)
		_game_ui->_end_bench();
}

const QString &ActiveWidgetEvent::action()
{
	if (!_bench_started) {
		_game_ui->_start_bench(_widget, _action);
		_bench_started = true;		
	}
	return _action;
}