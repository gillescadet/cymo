#ifndef TEST_THEORA_H
#define TEST_THEORA_H

#include <QtGui/QMainWindow>
#include "ui_test_theora.h"
#include "cymo_average_number.h"
#include "cymo_media_clip.h"
#include "cymo_ogg_clip.h"
#include "cymo_ogg_clip_stats_viewer.h"
#include "cymo_sound_player.h"

#include "theora/theora.h"
#include "vorbis/codec.h"

struct ALCdevice_struct;
struct ALCcontext_struct;

class StreamSelector;

namespace CYMO
{
	class DataStream;
	class FileStream;
	class SwitchClip;
}

class test_theora : public QMainWindow
{
	Q_OBJECT

public:
	test_theora(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_theora();

public:
	void external_log(const QString &log_message);

public:
	void timerEvent(QTimerEvent *event);

public slots:
	void on_playback_slider_valueChanged(int value);
	void on_buildButton_clicked();
	void on_muteButton_clicked(bool clicked);
	void on_playButton_clicked();
	void on_pauseButton_clicked();
	void on_flushButton_clicked();
	void on_stopButton_clicked();
	void on_testButton_clicked();
	void on_testSeekButton_clicked();
	void on_loadSeekButton_clicked();
	void on_saveSeekButton_clicked();
	void on_playseekButton_clicked();
	void on_setdurationButton_clicked();
	void on_volDownButton_clicked();
	void on_volUpButton_clicked();
	void on_audio_switch0_clicked();
	void on_audio_switch1_clicked();
	void on_audio_switch2_clicked();
	void on_audio_switch3_clicked();
	void on_video_switch0_clicked();
	void on_video_switch1_clicked();
	void on_video_switch2_clicked();
	void on_video_switch3_clicked();

signals:
	void external_log_added(const QString &log_message);
	void display_stats(const CYMO::OggClipStats &stats);

protected:
	void closeEvent(QCloseEvent *) { must_stop = true; }

private slots:
	void _log(const QString &log_message);
	void _on_add_archive();
	void _on_add_audio_clip();
	void _on_add_video_clip();
	void _on_open_file();
	void _clip_position_updated();
	void _on_select(CYMO::DataStream * stream, bool audio);

private:
	void _decode(FILE *infile);
	void _create_clip_switcher();

private:
	//audio
	void _check_feature_support();
	void _close_audio_device();
	void _init_audio_device(const QString &deviceName);

private:
	Ui::test_theoraClass ui;
	bool must_stop;
	CYMO::MediaClip *clip;
	CYMO::SwitchClip *clip_switcher;
	CYMO::FileStream *stream;
	CYMO::OggClipStatsViewer *stats_viewer;
	CYMO::SoundPlayer *sp;
	QVector<CYMO::MediaClip *> audio_clips;
	QVector<CYMO::MediaClip *> video_clips;
	QVector<CYMO::MediaClip *> clips;
	int timer_id;

private:
	//Theora/Vorbis
	void _queue_page(ogg_stream_state *to, ogg_stream_state *vo, ogg_page *og);
	int theora_p;
	int vorbis_p;

private:
	//OpenAL
	int mMinorVersion;
	int mMajorVersion;	
	ALCdevice_struct *mDevice;
	ALCcontext_struct *mContext;
	QTime sound_started;
	int last_elapsed_time;
	int last_elapsed_time_xps;
	int sample_count;
	int frame_count;
	CYMO::OggClipStats stats;
	QVector<CYMO::OggClipStatsViewer *> stat_viewers;
	StreamSelector *_stream_selector;
	CYMO::AverageNumber<int> sound_player_buffer_duration;
};

#endif // TEST_THEORA_H
