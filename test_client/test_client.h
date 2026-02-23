#ifndef TEST_CLIENT_H
#define TEST_CLIENT_H

#include <QtGui/QMainWindow>
#include "ui_test_client.h"

#include "cymo_net_game_player.h"

#include <QTime>

class test_client : public QMainWindow
{
	Q_OBJECT

public:
	test_client(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_client();

public slots:
	void on_connectButton_clicked(bool clicked);
	void on_createButton_clicked(bool clicked);
	void on_destroyButton_clicked(bool clicked);
	void on_statButton_clicked(bool clicked);
	void on_testButton_clicked(bool clicked);

public:
	void log(const QString log_message);

public:
	void timerEvent(QTimerEvent *event);

signals:
	void on_net_event(void *game_eventt);

private:
	Ui::test_clientClass ui;
	CYMO::NetGamePlayer *net_game_player;
	QTime base_time;
	int last_time;
};

#endif // TEST_CLIENT_H
