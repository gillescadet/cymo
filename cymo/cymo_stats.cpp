//Gilles Cadet (March 2010)

#include "cymo_stats.h"
#include "ui_cymo_stats.h"

#include "cymo_game_ui_event.h"

using namespace CYMO;

//Messenger

Stats::Stats() :
_ui(new Ui_Stats)
{
	_ui->setupUi(this);
}

Stats::~Stats()
{
	delete _ui;
}

void Stats::attach()
{
}

void Stats::detach()
{
}

void Stats::_set(const KeyValueList &stats)
{
	_ui->textEdit->setUpdatesEnabled(false);
	_ui->textEdit->clear();	
	for (KeyValueList::const_iterator it = stats.begin(); it != stats.end(); ++it)
		_ui->textEdit->append(it.key() + "= " + it.value());			
	_ui->textEdit->setUpdatesEnabled(true);
}

bool Stats::event(QEvent *event)
{
	switch (event->type()) {
	case WE_ACTIVE:
		{
			ActiveWidgetEvent *active_we = static_cast<ActiveWidgetEvent *>(event);
			if (active_we->action() == "set")
				_set(active_we->keys());
		}
		break;
	default:
		return QWidget::event(event);
	}
	return true;
}