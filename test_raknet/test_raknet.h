#ifndef TEST_RAKNET_H
#define TEST_RAKNET_H

#include <QtGui/QMainWindow>
#include "ui_test_raknet.h"

#include "RakPeerInterface.h"

class test_raknet : public QMainWindow
{
	Q_OBJECT

public:
	test_raknet(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_raknet();

public:
	void check(const QString log_message, bool value);
	void initialise(bool is_server);
	bool is_server() {return _is_server; }	
	void log(const QString log_message);
	RakPeerInterface *peer() {return _peer; }

public:
	void timerEvent(QTimerEvent *event);

public slots:
	void on_infoButton_clicked(bool clicked);
	void on_parseButton_clicked(bool clicked);
	void on_sendButton_clicked(bool clicked);

private:
	Ui::test_raknetClass ui;

	//raknet
	RakPeerInterface *_peer;
	bool _is_server;

};

#endif // TEST_RAKNET_H
