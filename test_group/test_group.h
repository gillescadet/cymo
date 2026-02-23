#ifndef TEST_GROUP_H
#define TEST_GROUP_H

#include <QtGui/QMainWindow>
#include "ui_test_group.h"

#include "cymo_event.h"

namespace CYMO
{
	class ChatService;
	class ChatServiceInterface;
	class GroupService;
	class GroupServiceInterface;
}

class test_group : public QMainWindow
{
	Q_OBJECT

public:
	test_group(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_group();

public slots:
	void on_createButton_clicked();
	void on_subscribeButton_clicked();
	void on_joinButton_clicked();
	void on_quitButton_clicked();
	void on_screenButton_clicked();
	void on_net_event(void *game_event);

public:
	void external_log(const QString &log_message);	

protected:
	void timerEvent(QTimerEvent *event);

signals:
	void external_log_added(const QString &log_message);

private slots:
	void _log(const QString &trace);

private:
	void _list_groups(int group_type);

private:
	Ui::test_groupClass ui;
	int _last_time;
	CYMO::GroupService *_group_service;
	CYMO::ChatService *_chat_service;
	CYMO::GroupServiceInterface *_group_service_interface;
	CYMO::ChatServiceInterface *_chat_service_interface;
	CYMO::EventType _event_type_join_group;
	CYMO::EventType _event_type_quit_group;
	CYMO::EventType _event_type_group_update;
	CYMO::EventType _event_type_chat;
};

#endif // TEST_GROUP_H
