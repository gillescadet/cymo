//Gilles Cadet (August 2009)

#ifndef CYMO_OGG_CLIP_DEBUGGER_H
#define CYMO_OGG_CLIP_DEBUGGER_H

#include "cymo_graphics.h"

#include <QWidget>
#include <QTime>

class Ui_OggClipDebugger;

namespace CYMO
{

	class OggClipStats;

	//OggClipDebugger
	class CYMO_GRAPHICS_API OggClipDebugger : public QWidget
	{

		Q_OBJECT

	public:
		OggClipDebugger(QWidget *parent = 0);
		virtual ~OggClipDebugger();

	public slots:				
		void on_stats_next_clicked(bool checked);
		void on_stats_pause_clicked(bool checked);
		void on_stats_slider_sliderMoved(int value);

	public:
		void add_stats(const OggClipStats &stats);
		void display_stats(const OggClipStats &stats);

	private:
		QTime _get_time(float elapsed_time);
		int _get_value(float elapsed_time);
		void _set_paused(bool paused);

	private:
		Ui_OggClipDebugger *_ui;
		QVector<OggClipStats> _stats;
		bool _paused;
		int _last_time;
		int _last_loop_count;

	};

}

#endif //CYMO_OGG_CLIP_DEBUGGER_H