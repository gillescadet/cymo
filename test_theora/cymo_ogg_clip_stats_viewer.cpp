//Gilles Cadet (August 2009)

#include "cymo_ogg_clip_stats_viewer.h"
#include "ui_cymo_ogg_clip_stats.h"
#include "cymo_ogg_clip.h"

using namespace CYMO;

//OggClipStatsViewer

OggClipStatsViewer::OggClipStatsViewer(QWidget *parent) : QWidget(parent)
{
	_ui = new Ui_OggClipStatsViewer();
	_ui->setupUi(this);
	_paused = false;
	_last_time = 0;
	_last_loop_count = 0;
}

OggClipStatsViewer::~OggClipStatsViewer()
{
	delete _ui;
}

QTime OggClipStatsViewer::_get_time(float elapsed_time)
{
	int ms = (int)(elapsed_time * 1000);
	const int h = ms / (60 * 60 * 1000);
	ms -= h * 60 * 60 * 1000;
	const int m = ms / (60 * 1000);
	ms -= m * 60 * 1000;
	const int s = ms / 1000;
	ms -= s * 1000;
	return QTime(h, m, s, ms);
}

int OggClipStatsViewer::_get_value(float elapsed_time)
{
	return ((int)(elapsed_time * 10)) % 100;
}

void OggClipStatsViewer::add_stats(const OggClipStats &stats)
{
	if (_paused) return;
	if (_stats.count() == 100) _stats.pop_front();
	if (!_stats.empty() && _stats.last() == stats)
		return;
	_stats.append(stats);
	_ui->stats_slider->setValue(_stats.size());
	display_stats(stats);
}

void OggClipStatsViewer::display_stats(const OggClipStats &stats)
{
	//status
	switch(stats.status) {
		case MCS_NONE: _ui->radioNone->setChecked(true); break;
		case MCS_ERROR: _ui->radioError->setChecked(true); break;
		case MCS_INITIALISING: _ui->radioInitializing->setChecked(true); break;
		case MCS_STOPPED: _ui->radioStopped->setChecked(true); break;
		case MCS_PLAYING: _ui->radioPlaying->setChecked(true); break;
		case MCS_FLUSHING: _ui->radioFlushing->setChecked(true); break;
		case MCS_PAUSED: _ui->radioPaused->setChecked(true); break;
		case MCS_SEEKING: _ui->radioSeeking->setChecked(true); break;
	}
	//all
	_ui->playback_time_edit->setTime(_get_time(stats.playback_time));
	_ui->playback_time_slider->setValue(_get_value(stats.playback_time));
	_ui->playback_speed_label->setText("x" + qNum(stats.playback_speed));
	const int loop_ms = (stats.loop_count - _last_loop_count) / (stats.real_time * 1000 - _last_time);
	if (!_last_loop_count) {
		_last_loop_count = stats.loop_count;
		_last_time = stats.real_time * 1000;
	}
	_ui->loop_count_label->setText(qNum(stats.loop_count));
	_ui->loop_count_progress->setValue(loop_ms);
	//video
	_ui->decoded_video_count_progress->setValue(stats.decoded_video_count);
	_ui->decoded_video_min_time_edit->setTime(_get_time(stats.decoded_video_min_time));
	_ui->decoded_video_min_time_slider->setValue(_get_value(stats.decoded_video_min_time));
	_ui->decoded_video_max_time_edit->setTime(_get_time(stats.decoded_video_max_time));
	_ui->decoded_video_max_time_slider->setValue(_get_value(stats.decoded_video_max_time));
	//_ui->free_video_count_progress->setValue(stats.free_video_count);
	_ui->dropped_video_count_progress->setValue(stats.dropped_video_count);
	//audio
	_ui->decoded_audio_count_progress->setValue(stats.decoded_audio_count);
	_ui->decoded_audio_min_time_edit->setTime(_get_time(stats.decoded_audio_min_time));
	_ui->decoded_audio_min_time_slider->setValue(_get_value(stats.decoded_audio_min_time));
	_ui->decoded_audio_max_time_edit->setTime(_get_time(stats.decoded_audio_max_time));
	_ui->decoded_audio_max_time_slider->setValue(_get_value(stats.decoded_audio_max_time));
	//_ui->free_audio_count_progress->setValue(stats.free_audio_count);
	_ui->dropped_audio_count_progress->setValue(stats.dropped_audio_count);
}

void OggClipStatsViewer::_set_paused(bool paused)
{
	_paused = paused;
	_ui->stats_pause->setChecked(paused);
}

void OggClipStatsViewer::on_stats_pause_clicked(bool checked)
{
	_set_paused(checked);
}

void OggClipStatsViewer::on_stats_next_clicked(bool checked)
{
	if (!_paused) on_stats_slider_sliderMoved(0);
	else on_stats_slider_sliderMoved(_ui->stats_slider->value()+1);
}

void OggClipStatsViewer::on_stats_slider_sliderMoved(int value)
{
	_set_paused(true);
	if (value < _stats.size()) {
		_ui->stats_slider->setValue(value);
		display_stats(_stats[value]);
	}
	else if (value > 0) 
		_ui->stats_slider->setValue(_stats.size());
}