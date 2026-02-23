//Gilles Cadet (August 2009)

#ifndef CYMO_RENDER_STATS_H
#define CYMO_RENDER_STATS_H

#include "cymo_precompiler.h"

#include <QWidget>

class Ui_RenderPerformances;

namespace CYMO
{

	class KeyValueList;
	
	class RenderStats : public QWidget
	{
		Q_OBJECT

	public:
		RenderStats();
		virtual ~RenderStats();

	protected:	
		bool event(QEvent *event);

	private:
		void _update(const KeyValueList &frame_stats);

	private:
		Ui_RenderPerformances *_ui;
	};
}

#endif //CYMO_RENDER_STATS_H
