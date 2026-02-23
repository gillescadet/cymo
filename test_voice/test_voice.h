#ifndef TEST_VOICE_H
#define TEST_VOICE_H

#include <QtGui/QMainWindow>
#include "ui_test_voice.h"

#include "cymo_audio_codec.h"
#include "cymo_average_number.h"
#include "cymo_codec_manager.h"
#include "cymo_file_stream.h"
#include "cymo_net_client_messenger.h"
#include "cymo_time64.h"
#include "cymo_media_clip.h"
#include "cymo_media_pool.h"
#include "cymo_sound_device.h"
#include "cymo_sound_capture.h"
#include "cymo_sound_player.h"
#include "cymo_voice_coder.h"
#include "cymo_voice_decoder.h"
#include "cymo_voice_echo_canceller.h"
#include "cymo_voice_jitter_filter.h"
#include "cymo_voice_time_synchronizer.h"

using namespace CYMO;

class test_voice : public QMainWindow
{
	Q_OBJECT

public:
	test_voice(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_voice();

public:
	void external_log(const QString &log_message);
	void init();

public slots:
	void on_startCaptureButton_clicked();
	void on_stopCaptureButton_clicked();
	void on_activeCompressionButton_clicked(bool clicked);
	void on_useVoiceAPIButton_clicked(bool clicked);
	void on_createMessengerButton_clicked(bool clicked);
	void on_useNetButton_clicked(bool clicked);
	void on_activeTraceButton_clicked(bool clicked);
	void on_suppressEchoButton_clicked(bool clicked);
	void on_openClipButton_clicked(bool clicked);
	void on_enqueueAndPlayButton_clicked(bool clicked);
	void on_updateValueButton_clicked(bool clicked);
	void on_propertyList_currentTextChanged(const QString & currentText);
	//too late -> garbage
	void on_talkButton_clicked(bool clicked);

	void on_net_event(void *game_event);

signals:
	void external_log_added(const QString &log_message);

protected:
	void timerEvent(QTimerEvent *event);

private slots:
	void _log(const QString &log_message);
	void _on_open_audio_clip();


private:
	void _add_properties(const QString &prefix, const KeyValueList &keys);
	void _refresh_properties();

private:
	Ui::test_voiceClass ui;
	SoundPlayer *_sound_player;
	SoundCapture *_sound_capture;
	AudioCoder *_audio_coder;
	AudioDecoder *_audio_decoder;
	VoiceCoder *_voice_coder;
	VoiceDecoder *_voice_decoder;
	AudioPreprocessor *_audio_preprocessor;
	bool capture_started;
	bool active_compression;
	int rate;
	MediaPool media_pool;
	int start_time;
	bool use_voice_api;
	bool use_net;
	bool active_trace;
	bool suppress_echo;
	bool use_audio_clip;	
	unsigned short outgoing_sequence_id;
	unsigned short incoming_sequence_id;
	int incoming_timestamp;
	int last_to_peer_id;
	bool enqueue_and_play;
	FILE *_f_trace_sending;
	FILE *_f_trace_play;
	FILE *_f_trace_play2;
	FILE *_f_trace_reception;
	FILE *_f_trace_capture;
	FileStream *audio_file_stream;
	NetClientMessenger *net_messenger;
	EventType event_talk_type;
	EventType event_player_type;
	MediaSound16 *last_played_sound;
	MediaClip *audio_clip;
	AverageNumber<int> time_offset;
	AverageNumber<int> sound_player_buffer_duration;
	AverageNumber<int> jitter_threasold;
	AverageNumber<int, float> suppress_echo_count;
	AverageNumberOverTime<int, int, 1000> played_sps;
	int sound_player_cut_count;
	int sound_player_max_buffer_duration;
	int tick_count;
	int late_count;
	VoiceTimeSynchronizer _time_synchronizer;
	VoiceJitterFilter _jitter_filter;
	VoiceEchoCanceller _echo_canceller;
	QString _property_codec;
	QString _property_key;
	QString _property_value;
	QQueue<size_t> _sound_player_history;
	bool _talk_started;
	int _talk_time_out;
	int talk_id;
};

#endif // TEST_VOICE_H
