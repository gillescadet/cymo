//Gilles Cadet (April 2010)

#include "test_group.h"

#include "cymo_event_manager.h"
#include "cymo_chat_service.h"
#include "cymo_chat_service_interface.h"
#include "cymo_group_service.h"
#include "cymo_group_service_interface.h"
#include "cymo_net_group.h"
#include "cymo_net_peer.h"
#include "cymo_service_manager.h"
#include "cymo_system.h"

#include <QApplication>
#include <QDesktopWidget>
#include <QtDebug>

using namespace CYMO;

test_group::test_group(QWidget *parent, Qt::WFlags flags) : QMainWindow(parent, flags),
_group_service(NULL),
_group_service_interface(NULL),
_chat_service(NULL),
_chat_service_interface(NULL)
{
	connect(this, SIGNAL(external_log_added(const QString &)), this, SLOT(_log(const QString &)), Qt::QueuedConnection);
	ui.setupUi(this);
	startTimer(10);
}

test_group::~test_group()
{	
}

void test_group::_log(const QString &trace)
{
	ui.textEdit->append(trace);
}

void test_group::timerEvent(QTimerEvent *event)
{
	const int elapsed_time = sys->elapsed_time();
	const int delta_time = elapsed_time - _last_time;
	_last_time = elapsed_time;
}

void test_group::external_log(const QString &log_message)
{
	emit external_log_added(log_message);
}

void test_group::on_net_event(void *void_game_event)
{	
	Event *game_event = reinterpret_cast<Event *>(void_game_event);
	const EventType game_event_type = game_event->type();	
	if (game_event_type == _event_type_join_group) { //join group
		NetGroupID group_id = game_event->params().value("group_id", "-1").toInt();
		qDebug() << "Receive Event: peer " + game_event->params().value("peer_id") + 
			" join group type " + qNum(group_id.type()) + ", index " +  qNum(group_id.index());
		_list_groups(group_id.type());
	}
	else if (game_event_type == _event_type_quit_group) { //quit group
		NetGroupID group_id = game_event->params().value("group_id", "-1").toInt();
		qDebug() << "Receive Event: peer " + game_event->params().value("peer_id") + 
			" quit group type " + qNum(group_id.type()) + ", index " +  qNum(group_id.index());
		_list_groups(group_id.type());
	}
	else if (game_event_type == _event_type_group_update) { //group update
		const int group_type = game_event->params().value("group_type", "-1").toInt();
		qDebug() << "Receive Event: group update type " + qNum(group_type);
		_list_groups(group_type);
	}
	else if (game_event_type == _event_type_chat) {
		QString text = game_event->params().value("text");
		const int from_peer_id = game_event->params().value("from_peer_id", "-1").toInt();
		qDebug() << "Receive Event: message \"" + text + "\" from " + qNum(from_peer_id);
		ui.messageEdit->append(NetPeer::instance()->get_peer_name(from_peer_id) + ": " + text);
	}
}

void test_group::on_createButton_clicked()
{
	if (!_group_service) {
		_group_service = static_cast<GroupService *>(ServiceManager::instance()->create_service("GROUP"));
		if (!_group_service) {
			qWarning() << "[test_group::on_subscribeButton_clicked] unable to create group service";
			return;
		}
		KeyValueList params;
		params.insert("group_class", "NetGroup");
		params.insert("group_object", "group");
		if (_group_service->initialise(params)) {
			_group_service->start();
			_group_service_interface = _group_service->service_interface();
			_event_type_join_group = EventManager::instance()->get_type("join_group");
			_event_type_quit_group =  EventManager::instance()->get_type("quit_group");
			_event_type_group_update =  EventManager::instance()->get_type("group_update");
			qDebug() << "Group service started...";
			ui.labelPeer->setText("Peer id: " + qNum(NetPeer::instance()->get_peer_id()));
		}
		else
			qWarning() << "[test_group::on_subscribeButton_clicked] unable to initialise group service";
	}
	if (!_chat_service) {
		//ChatService			
		_chat_service = static_cast<ChatService *>(ServiceManager::instance()->create_service("CHAT"));
		if (!_chat_service) {
			qWarning() << "[test_group::on_createButton_clicked] unable to create chat service";
			return;
		}
		KeyValueList params;
		params.insert("messenger_class", "NetMessenger");
		params.insert("messenger_object", "messenger");
		if (_chat_service->initialise(params)) {
			_chat_service->start();
			_chat_service_interface = _chat_service->service_interface();
			_event_type_chat = EventManager::instance()->get_type("chat");
			qDebug() << "Chat service started...";
		}
		else
			qWarning() << "[test_group::on_createButton_clicked] unable to initialise chat service";
	}
}

void test_group::on_subscribeButton_clicked()
{
	if (!_group_service_interface)
		return;
	qDebug() << "Subcribe to type " + qNum(ui.typeEdit->value());
	_group_service_interface->subscribe(ui.typeEdit->value());
}
	
void test_group::on_joinButton_clicked()
{
	if (!_group_service_interface)
		return;
	QList<QListWidgetItem *> items = ui.listWidget->selectedItems();
	if (items.size() == 1) {
		NetGroupID group_id = items[0]->data(Qt::UserRole).toInt();
		qDebug() << "Join group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index());
		_group_service_interface->join_group(group_id);
	}
}
	
void test_group::on_quitButton_clicked()
{
	if (!_group_service_interface)
		return;
	QList<QListWidgetItem *> items = ui.listWidget->selectedItems();
	if (items.size() == 1) {
		NetGroupID group_id = items[0]->data(Qt::UserRole).toInt();
		qDebug() << "Quit group type " + qNum(group_id.type()) + ", index " + qNum(group_id.index());
		_group_service_interface->quit_group(group_id);
	}
}

void test_group::_list_groups(int group_type)
{
	if (!_group_service_interface)
		return;
	ui.listWidget->clear();
	QVector<int> group_types = _group_service_interface->get_active_types();
	for (int i = 0; i < group_types.size(); i++) {
		const int group_type = group_types[i];
		QVector<CYMO::NetGroupID> group_ids = _group_service_interface->get_active_groups(group_type);
		qDebug() << "Group type " + qNum(group_type);
		for (int i = 0; i < group_ids.size(); i++) {
			CYMO::NetGroup* group = _group_service_interface->get_group(group_ids[i]);
			qDebug() << " - index " + qNum(group->group_id().index());
			QString item_str = "T" + qNum(group_type) + ", G" + qNum(group->group_id().index()) + " (" + qNum(group->size()) + ") ";			
			CYMO::NetGroup::Iterator it = group->get_peer_iterator();
			while (it.has_next()) {
				const int peer_id = group->get_next_peer(it);
				item_str += qNum(peer_id) + " ";
				qDebug() << "   - attached peer_id " + qNum(peer_id);				
			}
			if (group->owner() == NetPeer::instance()->get_peer_id())
				item_str += "*";
			QListWidgetItem *item = new QListWidgetItem(item_str);
			item->setData(Qt::UserRole, (int)group->group_id());
			ui.listWidget->addItem(item);
		}
	}
}

void test_group::on_screenButton_clicked()
{
	QDesktopWidget *dw = QApplication::desktop();
	for (int i = 0; i < dw->screenCount(); i++) {
		qDebug() << dw->availableGeometry(i);
		qDebug() << dw->screenGeometry(i);
	}
}