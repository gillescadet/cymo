//Gilles Cadet (December 2009)

#include "test_diapo.h"

#include "cymo_adaptative_image_interface.h"
#include "cymo_archive_manager.h"
#include "cymo_diapo.h"
#include "cymo_diapo_channel.h"
#include "cymo_diapo_manager.h"
#include "cymo_diapo_media_node.h"
#include "cymo_diapo_player.h"
#include "cymo_diapo_player_manager.h"
#include "cymo_diapo_player_ressource.h"
#include "cymo_diapo_slide.h"
#include "cymo_diapo_web_player_factory.h"
#include "cymo_image_codec.h"
#include "cymo_ogg_clip.h"
#include "cymo_ogg_clip_debugger.h"
#include "cymo_media.h"
#include "cymo_media_manager.h"
#include "cymo_media_pool.h"
#include "cymo_sound_device.h"
#include "cymo_sound_player.h"
#include "cymo_system.h"

#include <QFileDialog>
#include <QtDebug>

using namespace CYMO;

#define MAX_CLIP_COUNT_TO_DEBUG		2

#include <QFile>
#include <QTime>

#define DEBUG_SCHEDULER_STATS_STATS

class MyImageDecoder : public ImageDecoder
{
public:
	MyImageDecoder()
	{
		ImageCodec::instance()->register_decoder(this);
	}

public:
	MediaFrame *decode(MediaPool *pool, const QByteArray &image_data)
	{
		QImage image;
		if (!image.loadFromData(image_data)) {
			qWarning() << "[MyImageDecoder::decode] error while decodieng image";
			return NULL;
		}
		qDebug() << "[MyImageDecoder::decode] new image " + qNum(image.size().width()) + "x" + qNum(image.size().height()) + ", " + qNum(image.byteCount()) + " bytes";
		MediaFrame *frame = pool->get_frame(image.size());
		memcpy(frame->image(), image.bits(), image.byteCount());
		return frame;
	}
};

class MyMediaManagerListener : public MediaManagerListener
{
public:
	MyMediaManagerListener() : _elapsed_time(0)
	{
	}
	virtual ~MyMediaManagerListener()
	{
		for (int i = 0; i < _clip_debuggers.size(); i++)
			delete _clip_debuggers[i].first;
	}

public:
	void new_media_clip(const QString &type_name, MediaClip *clip)
	{
		if (type_name == "OGG" && _clip_debuggers.size() < MAX_CLIP_COUNT_TO_DEBUG) {
			OggClipDebugger *clip_debugger = new OggClipDebugger;
			_clip_debuggers.append(QPair<OggClipDebugger *, OggClip *>(clip_debugger, static_cast<OggClip *>(clip)));
			clip_debugger->show();
		}
	}

	void update(float delta_time)
	{
		_elapsed_time += delta_time;
		if (_elapsed_time >= 0.1f) {
			_elapsed_time = 0.0f;
			for (int i = 0; i < _clip_debuggers.size(); i++) {
				OggClipStats stats;
				_clip_debuggers[i].second->get_stats(stats);
				_clip_debuggers[i].first->add_stats(stats);
			}
		}
	}

private:
	QVector<QPair<OggClipDebugger *, OggClip *> > _clip_debuggers;
	float _elapsed_time;
};

MyImageDecoder my_image_decoder;
MyMediaManagerListener my_media_listener;

test_diapo::test_diapo(QWidget *parent, Qt::WFlags flags) : QMainWindow(parent, flags),
_image_list_count(-1),
_sound_list_count(-1),
_elapsed_time_stats(0)
{
	connect(this, SIGNAL(external_log_added(const QString &)), this, SLOT(_log(const QString &)), Qt::QueuedConnection);
	ui.setupUi(this);
	QDir archive_dir(QApplication::applicationDirPath() + "/media/archives");
	QStringList archives_files = archive_dir.entryList(QDir::Files);
	for (int i = 0; i < archives_files.size(); i++)
		ui.archiveCombo->addItem(archives_files[i]);
	QDir diapo_dir(QApplication::applicationDirPath() + "/media/diapos");
	QStringList diapos_files = diapo_dir.entryList(QDir::Files);
	for (int i = 0; i < diapos_files.size(); i++)
		ui.fileCombo->addItem(diapos_files[i]);
	DiapoPlayerManager::instance()->register_media_player_factory(new DiapoWebPlayerFactory);
	_player_ressource = DiapoPlayerManager::instance()->create_player_ressource();
	_diapo_player = DiapoPlayerManager::instance()->create_player();
	connect(_diapo_player, SIGNAL(playing(DiapoSlide *)), this, SLOT(_on_play(DiapoSlide *)));
	connect(_diapo_player, SIGNAL(preparing(DiapoSlide *)), this, SLOT(_on_prepare(DiapoSlide *)));
	connect(_diapo_player, SIGNAL(stopped(DiapoSlide *)), this, SLOT(_on_stop(DiapoSlide *)));	
	_sound_player = SoundDevice::instance()->create_sound_player();
	MediaManager::instance()->add_listener(&my_media_listener);
	startTimer(10);
}

test_diapo::~test_diapo()
{	
	DiapoPlayerManager::instance()->destroy_player(_diapo_player);
	DiapoPlayerManager::instance()->destroy_player_ressource(_player_ressource);
}

void test_diapo::_log(const QString &trace)
{
	ui.textEdit->append(trace);
}

void test_diapo::on_loadButton_clicked()
{
	QString fileName = QApplication::applicationDirPath() + "/media/archives/" + ui.archiveCombo->currentText();
	if (!QFile(fileName).exists()) {
		fileName = QFileDialog::getOpenFileName(this, tr("Load Archive"), ".//media//diapos", tr("Archive Files (*.archive.xml)"));
		ui.archiveCombo->addItem(fileName);	
	}
	if (fileName.isEmpty())
		return;		
	if (ArchiveManager::instance()->load_from_file(fileName))
		_log("Archive loaded");
	else
		_log("Unable to load archive");
}

void test_diapo::on_openButton_clicked()
{
	QString fileName = QApplication::applicationDirPath() + "/media/diapos/" + ui.fileCombo->currentText();
	if (!QFile(fileName).exists()) {
		fileName = QFileDialog::getOpenFileName(this, tr("Open Diapo"), ".//media//diapos", tr("Diapo Files (*.diapo.xml)"));
		ui.fileCombo->addItem(fileName);	
	}
	if (fileName.isEmpty())
		return;	
	QTime chrono;	
	chrono.start();
	_player_ressource->clear();
	Diapo *diapo = DiapoManager::instance()->load_diapo(fileName, _player_ressource);
	if (diapo) {		
		_log("Diapo loaded: " + qNum(chrono.elapsed()) + " ms");
		chrono.restart();		
		_diapo_player->initialise(diapo, _player_ressource);
		if (_diapo_player->status() == DPS_STOPPED)
			_log("Diapo player initialised: " + qNum(chrono.elapsed()) + " ms");
		else
			_log("Unable to initialise diapo player");
		chrono.restart();
	}
	else
		_log("Unable to load diapo " + fileName);	
}

QTime test_diapo::_ms_to_time(int position_ms)
{
	int ms = position_ms;
	const int h = ms / (60 * 60 * 1000);
	ms -= h * 60 * 60 * 1000;
	const int m = ms / (60 * 1000);
	ms -= m * 60 * 1000;
	const int s = ms / 1000;
	ms -= s * 1000;
	return QTime(h, m, s, ms);
}

void test_diapo::timerEvent(QTimerEvent *event)
{
	_update_position();
	if (_diapo_player->status() != DPS_PLAYING)
		return;
	const int elapsed_time = sys->elapsed_time();
	const int delta_time = elapsed_time - _last_time;
	_last_time = elapsed_time;
	//display frame
	_diapo_player->update(delta_time * 0.001f);
	while (1) {
		CYMO::MediaSound16 *sound = _diapo_player->get_next_sound();	
		if (!sound)
			break;
		_sound_player->enqueue_and_play(*sound);
	}
	CYMO::MediaFrame *frame = _diapo_player->get_next_frame();	
	if (frame) {
		DiapoSlide *slide = _diapo_player->get_current_slide();
		QStringList media_text; 
		media_text.append(_slide_to_text(slide));
		DiapoSlide *next1 = _diapo_player->diapo()->get_next_slide(slide);
		//DiapoSlide *next2 = _diapo_player->diapo()->get_next_slide(next1);
		//DiapoSlide *next3 = _diapo_player->diapo()->get_next_slide(next2);
		media_text.append("next: " + _slide_title(next1));
		//media_text.append("next2: " + _slide_title(next2));
		//media_text.append("next3: " + _slide_title(next3));
		AdaptativeImageInterface *aii = _diapo_player->get_adaptative_image_interface();
		if (aii) {
			const int image_level = aii->get_image_level();
			QSize s = aii->get_image_level_size(image_level);
			media_text.append("image size: " + qNum(s.width()) + "x" + qNum(s.height()));
			media_text.append("image weight: " + qNum(aii->get_image_level_weight(image_level)) + " kb/s");
		}
		ui.image_widget->update_image(QImage(frame->image(), frame->image_size().width(), frame->image_size().height(), QImage::Format_RGB32), media_text);
		_diapo_player->release_frame(frame);
	}
	//update interface
	AdaptativeImageInterface *aii = _diapo_player->get_adaptative_image_interface();
	AdaptativeSoundInterface *asi = _diapo_player->get_adaptative_sound_interface();
	const int aii_count = aii ? aii->get_image_level_count() : -1;
	const int asi_count = aii ? asi->get_sound_level_count() : -1;
	if (aii_count != _image_list_count || asi_count != _sound_list_count)
		_update_interface_list();
	//update stats
	my_media_listener.update(delta_time * 0.001f);
#ifdef DEBUG_SCHEDULER_STATS_STATS
	_elapsed_time_stats += delta_time;
	if (_elapsed_time_stats > 500) {		
		JobSchedulerStats stats;
		MediaManager::instance()->get_scheduler_stats(stats);
		KeyValueList stat_list;
		stat_list.insert("change_job_count", qNum(stats.change_job_count));
		stat_list.insert("get_next_job_count", qNum(stats.get_next_job_count));
		stat_list.insert("job_to_process_count", qNum(stats.job_to_process_count));
		stat_list.insert("release_job_count", qNum(stats.release_job_count));
		stat_list.insert("scheduled_job_count", qNum(stats.scheduled_job_count));
		stat_list.insert("thread_count", qNum(stats.thread_count));
		if (stats.thread_count)
			stat_list.insert("time_idled (%)", qNum(stats.time_idled * 100 / (stats.thread_count * _elapsed_time_stats)));
		_elapsed_time_stats = 0;
		ui.statsEdit->clear();
		for (KeyValueList::const_iterator it = stat_list.begin(); it != stat_list.end(); ++it)
			ui.statsEdit->append(it.key() + "= " + it.value());
	}
#endif
}

void test_diapo::on_playButton_clicked()	
{
	_last_time = sys->elapsed_time();
	_diapo_player->play();	
	_log("Play");
}
	
void test_diapo::on_stopButton_clicked()
{
	_diapo_player->stop();	
	_log("Stop");
}

QString test_diapo::_slide_title(DiapoSlide *slide)
{
	QString media_text = "no slide";
	if (slide) {
		switch(slide->node()->type()) {
			case DSNT_MEDIA: 
				media_text = static_cast<DiapoMediaNode *>(slide->node())->ressource();
				break;
			case DSNT_TRANSITION: 
				media_text = "transition";
				break;
			default: 
				media_text = "unknown";
				break;
		}
	}
	return media_text;
}

QString test_diapo::_slide_to_text(DiapoSlide *slide)
{	
	return _slide_title(slide) += ": " + _ms_to_time(_diapo_player->position() * 1000).toString("ss.zzz");
}

void test_diapo::_on_play(DiapoSlide *slide)
{
	_log("Playing : " + _slide_to_text(slide));
#if 0
	AdaptativeImageInterface *aii = _diapo_player->get_adaptative_image_interface();
	if (aii)
		aii->select_image_level(3);
#endif
	_update_interface_list();
}

void test_diapo::_on_prepare(DiapoSlide *slide)
{
	_log("Preparing : " + _slide_to_text(slide));	
}

void test_diapo::_on_stop(DiapoSlide *slide)
{
	_sound_player->stop();
	_log("Stopped : " + _slide_to_text(slide));
}

void test_diapo::_update_position()
{
	const int position_ms = _diapo_player->position() * 1000;
	ui.timeSlider->setValue(position_ms * 0.001f);
	ui.timeEdit->setTime(_ms_to_time(position_ms));
}

void test_diapo::external_log(const QString &log_message)
{
	emit external_log_added(log_message);
}

void test_diapo::_update_interface_list()
{
	_log("update_interface_list");
	//images
	ui.imageList->clear();
	AdaptativeImageInterface *aii = _diapo_player->get_adaptative_image_interface();
	_image_list_count = -1;
	if (aii) {		
		const int level = aii->get_image_level();
		for (int i = 0; i < aii->get_image_level_count(); i++) {
			const int w = aii->get_image_level_weight(i);
			const QSize s = aii->get_image_level_size(i);
			const QString level_mark = (i == level) ? "x " : ". ";
			QString level = level_mark + "Level " + qNum(i) + ": weight of " + qNum(w) + ", size of " + qNum(s.width()) + "x" + qNum(s.height());
			QListWidgetItem *item = new QListWidgetItem(level);
			item->setData(1, i);
			ui.imageList->addItem(item);
		}
		_image_list_count = aii->get_image_level_count();
	}
	if (_image_list_count <= 0)
		ui.imageList->addItem("no image level");
	//douns
	ui.soundList->clear();
	AdaptativeSoundInterface *asi = _diapo_player->get_adaptative_sound_interface();
	_sound_list_count = -1;
	if (asi) {		
		const int level = asi->get_sound_level();
		for (int i = 0; i < asi->get_sound_level_count(); i++) {
			const int w = asi->get_sound_level_weight(i);
			const QString level_mark = (i == level) ? "x " : ". ";
			QString level = level_mark + "Level " + qNum(i) + ": weight of " + qNum(w);
			QListWidgetItem *item = new QListWidgetItem(level);
			item->setData(1, i);
			ui.soundList->addItem(item);
		}
		_sound_list_count = asi->get_sound_level_count();
	}	
	if (_sound_list_count <= 0)
		ui.soundList->addItem("no sound level");
}

void test_diapo::on_imageList_itemDoubleClicked(QListWidgetItem * item)
{
	int level = item->data(1).toInt();
	AdaptativeImageInterface *aii = _diapo_player->get_adaptative_image_interface();
	if (aii)
		aii->select_image_level(level);
	_log("Select level: " + qNum(level));
}

void test_diapo::on_soundList_itemDoubleClicked(QListWidgetItem * item)
{
	int level = item->data(1).toInt();
	AdaptativeSoundInterface *asi = _diapo_player->get_adaptative_sound_interface();
	if (asi)
		asi->select_sound_level(level);
	_log("Select level: " + qNum(level));
}

void test_diapo::on_setPositionButton_clicked()
{
	const int pos = ui.positionEdit->text().toInt();
	_diapo_player->set_position(pos);	
	_log("Set Position: " + qNum(pos) + "s");
}

void test_diapo::on_muteButton_clicked(bool checked)
{
	_diapo_player->mute(!checked);
	_log("Volume: " + qNum(checked));
}