#include "test_voice.h"

#include "cymo_audio_format.h"
#include "cymo_net_handle_factory.h"
#include "cymo_media.h"
#include "cymo_media_clip.h"
#include "cymo_media_manager.h"
#include "cymo_net_handle.h"
#include "cymo_event_manager.h"
#include "cymo_net_peer.h"
#include "cymo_voice_manager.h"
#include "cymo_system.h"

#include <math.h>

#include <QFileDialog>

//test_voice

test_voice::test_voice(QWidget *parent, Qt::WFlags flags)
: QMainWindow(parent, flags),
capture_started(false),
active_compression(false),
use_voice_api(false),
use_net(false),
_audio_coder(NULL),
_audio_decoder(NULL),
_voice_coder(NULL),
_voice_decoder(NULL),
_audio_preprocessor(NULL),
net_messenger(NULL),
active_trace(false),
suppress_echo(false),
_f_trace_sending(NULL),
_f_trace_reception(NULL),
_f_trace_play(NULL),
_f_trace_play2(NULL),
_f_trace_capture(NULL),
last_to_peer_id(-1),
audio_clip(NULL),
use_audio_clip(false),
rate(0),
enqueue_and_play(true),
tick_count(0),
_talk_started(0),
talk_id(0)
{
	connect(this, SIGNAL(external_log_added(const QString &)), this, SLOT(_log(const QString &)), Qt::QueuedConnection);	
	ui.setupUi(this);
}

void test_voice::init()
{	
	connect(ui.actionOpen, SIGNAL(triggered()), this, SLOT(_on_open_audio_clip()));	
	_sound_player = SoundDevice::instance()->create_sound_player();
	//_sound_player->set_history(&_sound_player_history);
	_sound_capture = SoundDevice::instance()->create_sound_capture();	
	startTimer(5);
	NetPeer::instance();
}

test_voice::~test_voice()
{
	if (_f_trace_sending) 
		fclose(_f_trace_sending);
	if (_f_trace_reception) 
		fclose(_f_trace_reception);
	if (_f_trace_play)
		fclose(_f_trace_play);
	if (_f_trace_play2)
		fclose(_f_trace_play2);
	if (_f_trace_reception)
		fclose(_f_trace_reception);
}

void test_voice::_refresh_properties()
{
	ui.propertyList->clear();
	if (_voice_coder) {
		_add_properties("coder", _voice_coder->coder()->get_properties());
		if (_voice_coder->preprocessor())
			_add_properties("preprocessor", _voice_coder->preprocessor()->get_properties());
	}
	if (_voice_decoder)
		_add_properties("decoder", _voice_decoder->decoder()->get_properties());
}

void test_voice::_add_properties(const QString &prefix, const KeyValueList &keys)
{
	for (KeyValueList::const_iterator it = keys.begin(); it != keys.end(); ++it)
		ui.propertyList->addItem(prefix.toUpper() + "::" + it.key() + "=" + it.value());
}

void test_voice::on_startCaptureButton_clicked()
{
	if (capture_started)
		return;
	const int new_rate = ui.rateBox->value();
	if (new_rate != rate) {
		rate = new_rate;
		KeyValueList params;
		params.insert("rate", qNum(rate));
		int frame_size;
		if (use_voice_api) {
			if (_voice_coder)
				VoiceManager::instance()->destroy_voice_coder(_voice_coder);
			if (_voice_decoder)
				VoiceManager::instance()->destroy_voice_decoder(_voice_decoder);			
			_voice_coder = VoiceManager::instance()->create_voice_coder();
			_voice_coder->initialise("SPEEX", params);;
			_voice_decoder = VoiceManager::instance()->create_voice_decoder();			
			_voice_decoder->initialise("SPEEX", params);
			frame_size = _voice_coder->frame_size();
			_refresh_properties();
		}
		else {
			if (_audio_coder)
				CodecManager::instance()->destroy_audio_coder(_audio_coder);
			if (_audio_decoder)
				CodecManager::instance()->destroy_audio_decoder(_audio_decoder);		
			_audio_coder = CodecManager::instance()->create_audio_coder("SPEEX", params);
			_audio_decoder = CodecManager::instance()->create_audio_decoder("SPEEX", params);
			frame_size = _audio_coder->frame_size();
		}	
		params.insert("frame_size", qNum(frame_size));
		if (_audio_preprocessor)
			CodecManager::instance()->destroy_audio_preprocessor(_audio_preprocessor);			
		_audio_preprocessor = CodecManager::instance()->create_audio_preprocessor("SPEEX", params);
		if (audio_clip) {
			audio_clip->initialise(audio_file_stream, 1.0f, frame_size);
			while (audio_clip->status() == MCS_INITIALISING)
				qApp->processEvents();
		}
	}
	if (audio_clip && audio_clip->audio_format() == AudioFormat(rate, 1, 2)) {
		use_audio_clip = true;
		audio_clip->play();
	}
	else
		use_audio_clip = false;
	ui.textEdit->append("Use Audio Clip: " + qNum(use_audio_clip));
	incoming_timestamp = 0;
	last_played_sound = NULL;
	time_offset.reset();
	sound_player_buffer_duration.reset();
	jitter_threasold.reset();
	suppress_echo_count.reset();
	_echo_canceller.clear();
	sound_player_cut_count = 0;
	sound_player_max_buffer_duration = 250;
	late_count = 0;
	_time_synchronizer.reset();
	_sound_player_history.clear();
	_jitter_filter.reset(50);
	_talk_started = 0;
	//_sound_capture->start(rate, 1, 2, 0);	
	start_time = sys->current_time();	
	capture_started = true;
	ui.textEdit->append("Capture started: " + qNum(capture_started));
}

void test_voice::on_stopCaptureButton_clicked()
{
	if (audio_clip)
		audio_clip->stop();
	_sound_capture->stop();
	_sound_player->stop();
	capture_started = false;
	if (last_played_sound)
		last_played_sound->_release();
	ui.textEdit->append("Capture stopped: " + qNum(capture_started));
}

void test_voice::on_activeCompressionButton_clicked(bool clicked)
{
	active_compression = clicked;
	ui.textEdit->append("Active compression: " + qNum(active_compression));
}

void test_voice::on_useVoiceAPIButton_clicked(bool clicked)
{
	use_voice_api = clicked;
	ui.textEdit->append("Use voice API: " + qNum(use_voice_api));
}

void test_voice::timerEvent(QTimerEvent *event)
{
	if (!capture_started)
		return;	
	tick_count += 5;
	if (tick_count >= 50) {
		if (net_messenger) {
			ui.sendKBSBar->setValue(__min(ui.sendKBSBar->maximum(), net_messenger->get_voice_send_kbs()));
			ui.recvKBSBar->setValue(__min(ui.recvKBSBar->maximum(), net_messenger->get_voice_recv_kbs()));
		}
		tick_count = 0;
		if (_talk_started) {
			int talk_remaining_time = _talk_time_out - (sys->current_time() - start_time);
			talk_remaining_time = __max(0, talk_remaining_time);			
			if (talk_remaining_time == 0) {
				ui.dial->setValue(0);		
				ui.talkButton->setText("TALK");
				_talk_started = false;				
				talk_id++;
				_sound_capture->stop();
				_sound_player->set_volume(1.0);				
			}
			else if (talk_remaining_time < ui.dial->maximum() - 100) {
				ui.dial->setValue(talk_remaining_time);		
				//_sound_player->set_volume(((float)ui.dial->maximum() - talk_remaining_time) / ui.dial->maximum());				
			}
		}
	}
	if (use_voice_api) {		
		if (use_audio_clip) { //audio clip capture		
			audio_clip->set_playback_time((sys->current_time() - start_time) * 0.001f);
			MediaSound16 *audio_clip_sound = audio_clip->get_next_sound(0.0f, 0.010f);			
			if (audio_clip_sound) {				
#if 0
				if (active_trace)
					fprintf(_f_trace_sending, "%d %d %d %d\n", 
					audio_clip_sound->sample_pos(),
					audio_clip_sound->sample_count(),
					audio_clip_sound->sample_pos() / audio_clip_sound->sample_count(), 
					(quint64)audio_clip_sound->sample_pos() * 1000 / (int)audio_clip_sound->rate());
#endif	

				MediaSound16 *to_capture = _voice_coder->get_empty_sound_to_capture(audio_clip_sound->sample_pos());				
				to_capture->copy_data(*audio_clip_sound);	
				_voice_coder->encode_sound(to_capture);
			}
		}
		else if (_talk_started) { //microphone capture		
			MediaSound16 *to_capture = _voice_coder->get_empty_sound_to_capture(_sound_capture->sample_pos());				
			if (_sound_capture->capture(to_capture, _voice_coder->frame_size())) {
				const int capture_timestamp = (sys->current_time() -  start_time) * _voice_coder->format().rate() / 1000 - _voice_coder->frame_size();				
				if (suppress_echo && _voice_coder->preprocessor()) {
					const int ec_count = _echo_canceller.suppress_echo(to_capture, capture_timestamp, _voice_coder->preprocessor());
					suppress_echo_count.add(ec_count);
					if (suppress_echo_count.is_updated())
						_log("Echo suppress count: " + qNum(suppress_echo_count.average()));
				}
				_voice_coder->encode_sound(to_capture);
				if (active_trace)
					fprintf(_f_trace_capture, "%d %d %d\n", to_capture->sample_pos(), capture_timestamp, _voice_coder->frame_size());
			}
			else
				_voice_coder->release_empty_sound_to_capture(to_capture);
		}
		//get next coded
		MediaCompressedSound *compressed_sound = _voice_coder->get_next_coded_sound();
		if (compressed_sound) {
			if (use_net) { //send
				if (!net_messenger->is_voice_channel_opened()) {
					KeyValueList params;
					params.insert("rate", qNum(_voice_coder->format().rate()));
					net_messenger->open_voice_channel("SPEEX", params);
				}
				//to_peer_id
				int to_peer_id = NetPeer::instance()->get_peer_id(ui.playerBox->currentText());
				if (to_peer_id < 0)
					to_peer_id = NetPeer::instance()->get_peer_id();
				if (to_peer_id != last_to_peer_id) {
					_log("Send to :" + NetPeer::instance()->get_peer_name(to_peer_id));
					last_to_peer_id = to_peer_id;
				}
				net_messenger->send_voice(compressed_sound->to_data(), talk_id, compressed_sound->sample_pos(), to_peer_id);
#if 0
				if (active_trace)
					fprintf(_f_trace_sending, "%d %d %d %d\n", 
					compressed_sound->sample_pos(),
					_voice_coder->frame_size(),
					compressed_sound->sample_pos() / _voice_coder->frame_size(), 
					(quint64)compressed_sound->sample_pos() * 1000 / (int)_voice_coder->rate());
#endif	
			}
			else { //decode
				MediaCompressedSound *to_decode_sound = _voice_decoder->get_empty_sound_to_decode(compressed_sound->sample_pos());
				to_decode_sound->copy_data(*compressed_sound);			
				_voice_decoder->decode_sound(to_decode_sound);
			}
			_voice_coder->release_coded_sound(compressed_sound);
		}
		//get next play
		MediaSound16 *sound_to_play = _voice_decoder->get_next_sound_to_play();
		if (sound_to_play) {
			//sound_player_buffer_duration.add((sound_to_play->position() - _sound_player->position()) * 1000);
			const int buffer_duration = _sound_player->duration() * 1000;
			sound_player_buffer_duration.add(buffer_duration);
			if (sound_player_buffer_duration.is_updated())
				ui.playerBufferBar->setValue(__min(ui.playerBufferBar->maximum(), sound_player_buffer_duration.average()));
#if 1
			if (buffer_duration > sound_player_max_buffer_duration) {
				_sound_player->stop();
				sound_player_cut_count++;
				//ui.cutCountBar->setValue(__min(ui.cutCountBar->maximum(), sound_player_cut_count));
			}
#endif
			if (enqueue_and_play) {				
				_sound_player->enqueue_and_play(*sound_to_play);		
				if (suppress_echo) {
					const int play_timestamp = (sys->current_time() -  start_time + buffer_duration) * _voice_decoder->format().rate() / 1000;
					_echo_canceller.add_played_sound(*sound_to_play, play_timestamp);
				}
				if (active_trace) {
					const int time_pos = sys->current_time() - start_time;
					fprintf(_f_trace_play, "%d %d %d\n", sound_to_play->sample_pos() * 1000 / (int)sound_to_play->rate(), time_pos, buffer_duration);
				}
				played_sps.add(sound_to_play->sample_count(), sys->current_time() - start_time);
				if (played_sps.is_updated())
					ui.spsBar->setValue(__min(ui.spsBar->maximum(), played_sps.average()));

			}			
			_voice_decoder->release_sound_to_play(sound_to_play);
#if 0
			const int activity = _voice_decoder->decoder()->get_property("activity").toInt();
			_sound_player->set_volume(activity ? 0 : 1);
#endif

		}
#if 0
		//process sound
		const int sound_processed = _sound_player->process();
		while (!_sound_player_history.isEmpty()) {
			if (active_trace) {
				size_t sample_pos = _sound_player_history.dequeue();
				const int time_pos = NetPeer::instance()->time() - start_time;
				fprintf(_f_trace_play2, "%d %d\n", sample_pos * 1000 / _voice_decoder->format().rate(), time_pos);
			}
		}
#endif
	}
	else {
		MediaSound16 *sound = NULL;		
		if (use_audio_clip) {
			audio_clip->set_playback_time((sys->current_time() - start_time) * 0.001f);
			sound = audio_clip->get_next_sound();
		}
		else {
			sound = media_pool.get_sound16(1, rate, _sound_capture->sample_pos());
			if (!_sound_capture->capture(sound, _audio_coder->frame_size())) {
				sound->_release();
				sound = NULL;
			}
		}
		if (sound) {
			if (active_compression) {
				MediaCompressedSound *compressed_sound = static_cast<MediaCompressedSound *>(media_pool.get_sound8(1, rate, sound->sample_pos()));
				_audio_coder->encode(sound, compressed_sound);
				_audio_decoder->decode(compressed_sound, sound);		
				compressed_sound->_release();
			}
			int cur_time = sys->current_time() - start_time;
#if 0
			const int diff = cur_time - last_time;
#else
			const int diff = cur_time - (quint64)sound->sample_pos() * 1000 / rate;
#endif
			time_offset.add(diff);
			if (time_offset.is_updated())
				ui.timeOffsetBar->setValue(__min(ui.timeOffsetBar->maximum(), time_offset.average()));
			if (suppress_echo) {
				if (last_played_sound) {
					MediaSound16 *filtered_sound = media_pool.get_sound16(1, rate, _sound_capture->sample_pos());
					_audio_preprocessor->suppress_echo(sound, last_played_sound, filtered_sound);
					last_played_sound->_release();
					last_played_sound = NULL;
					sound->_release();
					sound = filtered_sound;
				}
			}
			sound_player_buffer_duration.add(_sound_player->duration() * 1000);
			if (sound_player_buffer_duration.is_updated())
				ui.playerBufferBar->setValue(__min(ui.playerBufferBar->maximum(), sound_player_buffer_duration.average()));
			if (enqueue_and_play)
				_sound_player->enqueue_and_play(*sound);		
			if (suppress_echo) {
				Q_ASSERT_X(last_played_sound == NULL, "timer", "last_played_sound not NULL");
				last_played_sound = sound;
				sound = NULL;
			}
			if (sound)
				sound->_release();
		}
	}
}

void test_voice::on_createMessengerButton_clicked(bool clicked)
{
	if (!net_messenger) { //create it
		NetHandle *nh = NetClientHandleFactory::instance()->create_handle(ui.handleEdit->text());
		net_messenger = dynamic_cast<NetClientMessenger *>(nh->object());
		if (!net_messenger) {
			NetClientHandleFactory::instance()->destroy_handle(nh);
			ui.textEdit->append("Unable to create NetClientMessenger");
		}
	}
	if (net_messenger) {
		ui.textEdit->append("Net messenger created");
	}
}

void test_voice::on_useNetButton_clicked(bool clicked)
{
	use_net = clicked && net_messenger != NULL;
	ui.textEdit->append("Use NET: " + qNum(use_net));
}

void test_voice::on_net_event(void *void_game_event)
{
	Event *game_event = reinterpret_cast<Event *>(void_game_event);
	event_talk_type = EventManager::instance()->get_type("talk");
	event_player_type =  EventManager::instance()->get_type("new_player");
	if (game_event->type() == event_talk_type) {
		if (use_net) {
			const int timestamp = game_event->params().value("timestamp", "-1").toInt();
			if (timestamp <= incoming_timestamp) {
				_time_synchronizer.reset();
				qDebug() << "RESET TIMESTAMP " + qNum(timestamp) + " <= " + qNum(incoming_timestamp);
			}
			incoming_timestamp = timestamp;
			const int reception_time = sys->current_time() - start_time ;
			const int incoming_time = incoming_timestamp * 1000 / _voice_decoder->format().rate() + 10000;				
			_time_synchronizer.synchronize(reception_time, incoming_time);
			const int espected_reception_time = _time_synchronizer.get_espected_reception_time(incoming_time);
			const int jitter = reception_time - espected_reception_time;
			if (active_trace)
				fprintf(_f_trace_reception, "%d %d %d %d %d %d\n", 
				incoming_timestamp, 
				incoming_time, 
				reception_time, 
				espected_reception_time, 
				_time_synchronizer.time_offset(), 
				jitter);
			time_offset.add(jitter);
			if (time_offset.is_updated())
				ui.timeOffsetBar->setValue(__max(ui.timeOffsetBar->minimum(), __min(ui.timeOffsetBar->maximum(), time_offset.average())));
			//compute dynamic interpacket arrival time threasold
			_jitter_filter.update(jitter);
			jitter_threasold.add(_jitter_filter.threasold());
			if (jitter_threasold.is_updated())
				ui.diffBar->setValue(__max(ui.diffBar->minimum(), __min(ui.diffBar->maximum(), jitter_threasold.average())));
			if (jitter > _jitter_filter.threasold()) { //skip late packets
				late_count++;
				ui.lateCountBar->setValue(__min(ui.lateCountBar->maximum(), late_count));
				_sound_player->stop();
				sound_player_cut_count++;
				//ui.cutCountBar->setValue(__min(ui.cutCountBar->maximum(), sound_player_cut_count));
			}
			else {
				MediaCompressedSound *sound = _voice_decoder->get_empty_sound_to_decode(incoming_timestamp);
				sound->from_data(game_event->data());
				_voice_decoder->decode_sound(sound);
			}
		}
	}
	else if (game_event->type() == event_player_type) {
		const QString player_name = game_event->params().value("name");
		if (ui.playerBox->findText(player_name) < 0)
			ui.playerBox->addItem(player_name);
	}
}

void test_voice::external_log(const QString &log_message)
{
	emit external_log_added(log_message);
}

void test_voice::_log(const QString &log_message)
{
	ui.textEdit->append(log_message);
}

void test_voice::on_activeTraceButton_clicked(bool clicked)
{
	active_trace = clicked;
	if (active_trace) {
		_f_trace_sending = fopen("trace_sending.log", "wt");
		_f_trace_reception = fopen("trace_reception.log", "wt");
		_f_trace_play = fopen("trace_play.log", "wt");
		_f_trace_play2 = fopen("trace_play2.log", "wt");
		_f_trace_capture = fopen("trace_capture.log", "wt");
	}
	else {
		if (_f_trace_sending) 
			fclose(_f_trace_sending);
		if (_f_trace_reception)
			fclose(_f_trace_reception);
		if (_f_trace_play)
			fclose(_f_trace_play);
		if (_f_trace_play2)
			fclose(_f_trace_play2);
		if (_f_trace_capture)
			fclose(_f_trace_capture);
		_f_trace_sending = NULL;
		_f_trace_reception = NULL;
		_f_trace_play = NULL;
		_f_trace_play2 = NULL;
		_f_trace_capture = NULL;
	}
	ui.textEdit->append("Active Trace: " + qNum(_f_trace_sending != NULL));
}

void test_voice::on_suppressEchoButton_clicked(bool clicked)
{
	suppress_echo = clicked;
	ui.textEdit->append("Suppress Echo: " + qNum(suppress_echo));
}

void test_voice::_on_open_audio_clip()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("Open Audio Clip"), ".//media//videos", tr("Audio Files (*.*)"));
	MediaClip *media_clip = MediaManager::instance()->create_media_clip("OGG");
	if (media_clip) {
		audio_clip = media_clip;
		audio_file_stream = new FileStream(fileName);
		_log("Audio file opened");
	}
}

void test_voice::on_openClipButton_clicked(bool clicked)
{
	QString fileName = ui.fileEdit->text();
	MediaClip *media_clip = MediaManager::instance()->create_media_clip("OGG");
	if (media_clip) {
		audio_clip = media_clip;
		audio_file_stream = new FileStream(fileName);
		_log("Audio file opened");
	}
}

void test_voice::on_enqueueAndPlayButton_clicked(bool clicked)
{
	enqueue_and_play = clicked;
	ui.textEdit->append("Enqueue and play: " + qNum(enqueue_and_play));
}

void test_voice::on_propertyList_currentTextChanged(const QString & currentText)
{
	if (currentText.isEmpty()) {
		_property_codec = "";
		ui.propertyEdit->setText("(select a property)");
	}
	else {
		QStringList codec_and_property = currentText.split("::");
		_property_codec = codec_and_property[0];
		QStringList key_and_value = codec_and_property[1].split("=");
		_property_key = key_and_value[0];
		_property_value = key_and_value[1];
		ui.propertyEdit->setText(_property_value);
		_log("Codec: " + _property_codec);
		_log("Key: " + _property_key);
		_log("Value: " + _property_value);
	}
}

void test_voice::on_updateValueButton_clicked(bool clicked)
{
	_property_value = ui.propertyEdit->text();
	if (_property_codec == "CODER") {
		_voice_coder->coder()->set_property(_property_key, _property_value);
		_refresh_properties();
	}
	else if (_property_codec == "PREPROCESSOR") {
		_voice_coder->preprocessor()->set_property(_property_key, _property_value);
		_refresh_properties();
	}
	else if (_property_codec == "DECODER") {
		_voice_decoder->decoder()->set_property(_property_key, _property_value);
		_refresh_properties();
	}
	else
		_log("No codec");
}

void test_voice::on_talkButton_clicked(bool clicked)
{	
	if (!_talk_started)
		_sound_capture->start(rate, 1, 2, 0);
	//_sound_player->set_volume(0.0);	
	_talk_time_out = sys->current_time() - start_time + ui.dial->maximum();
	ui.dial->setValue(ui.dial->maximum());
	ui.talkButton->setText("TALK NOW!");
	_talk_started = true;
}