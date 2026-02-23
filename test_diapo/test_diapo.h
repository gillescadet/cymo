//Gilles Cadet (December 2009)

#ifndef TEST_DIAPO_H
#define TEST_DIAPO_H

#include <QtGui/QMainWindow>
#include "ui_test_diapo.h"

#include <QTime>

namespace CYMO
{	
	class DiapoPlayer;
	class DiapoPlayerRessource;
	class DiapoSlide;
	class SoundPlayer;
}

using namespace CYMO;

class test_diapo : public QMainWindow
{
	Q_OBJECT

public:
	test_diapo(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_diapo();

public slots:
	void on_imageList_itemDoubleClicked(QListWidgetItem * item);
	void on_soundList_itemDoubleClicked(QListWidgetItem * item);
	void on_muteButton_clicked(bool checked);
	void on_loadButton_clicked();
	void on_openButton_clicked();
	void on_playButton_clicked();
	void on_setPositionButton_clicked();
	void on_stopButton_clicked();	

public:
	void external_log(const QString &log_message);	

protected:
	void timerEvent(QTimerEvent *event);

signals:
	void external_log_added(const QString &log_message);

private slots:
	void _log(const QString &trace);
	void _on_play(DiapoSlide *slide);
	void _on_prepare(DiapoSlide *slide);
	void _on_stop(DiapoSlide *slide);	

private:
	QTime _ms_to_time(int position_ms);
	QString _slide_title(DiapoSlide *slide);
	QString _slide_to_text(DiapoSlide *slide);
	void _update_interface_list();
	void _update_position();

private:
	Ui::test_diapoClass ui;
	CYMO::DiapoPlayer *_diapo_player;
	CYMO::DiapoPlayerRessource *_player_ressource;
	int _last_time;
	int _image_list_count;
	int _sound_list_count;
	CYMO::SoundPlayer *_sound_player;
	int _elapsed_time_stats;
};

#endif // TEST_DIAPO_H
