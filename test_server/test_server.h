#ifndef TEST_SERVER_H
#define TEST_SERVER_H

#include <QtGui/QMainWindow>
#include "ui_test_server.h"

#include <QTime>

#include "cymo_net_game_master.h"

class test_server : public QMainWindow
{
	Q_OBJECT

public:
	test_server(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_server();

public slots:
	void on_startButton_clicked(bool clicked);

public:
	void log(const QString log_message);

public:
	void timerEvent(QTimerEvent *event);

private:
	Ui::test_serverClass ui;
	CYMO::NetGameMaster *net_game_master;
	QTime base_time;
	int last_time;
};

#endif // TEST_SERVER_H
