//Gilles Cadet (August 2009)

#include "cymo_render_stats.h"
#include "cymo_game_ui_event.h"
#include "cymo_key_value_list.h"

#include "ui_cymo_render_performances.h"

using namespace CYMO;

RenderStats::RenderStats() :
_ui(new Ui_RenderPerformances)
{
	_ui->setupUi(this);
}

RenderStats::~RenderStats()
{
	delete _ui;
}

void RenderStats::_update(const KeyValueList &frame_stats)
{
	_ui->mBarFrame->setValue(frame_stats.value("fps", "0").toInt());	
	_ui->mBarBatch->setValue(frame_stats.value("batch_count", "0").toInt());	
	_ui->mBarTriangle->setValue(frame_stats.value("triangle_count", "0").toInt());	
	_ui->mBarSpike->setValue(frame_stats.value("spike", "0").toInt());	
}

bool RenderStats::event(QEvent *event)
{
	switch (event->type()) {
	case WE_ACTIVE:
		{
			ActiveWidgetEvent *active_we = static_cast<ActiveWidgetEvent *>(event);
			if (active_we->action() == "update")
				_update(active_we->keys());
		}
		break;
	default:
		return QWidget::event(event);
	}
	return true;
}