//Gilles Cadet (November 2009)

#include "cymo_messenger.h"

#include "cymo_world.h"
#include "cymo_chat_service_interface.h"
#include "cymo_net_group_id.h"
#include "cymo_net_service_interface.h"
#include "cymo_voice_service_interface.h"
#include "cymo_system.h"
#include "cymo_game_ui_event.h"
#include "cymo_version.h"

#include "ui_cymo_messenger.h"

using namespace CYMO;

//Messenger

Messenger::Messenger() :
_ui(new Ui_Messenger),
_time_out(0),
_last_click_time(0),
_sendind_message(false)
{
	_ui->setupUi(this);
	_icon_chat_off.addFile(QString::fromUtf8(":/messenger/resources/images/chat_gris.png"), QSize(64, 64), QIcon::Normal, QIcon::Off);
	_icon_chat_on.addFile(QString::fromUtf8(":/messenger/resources/images/chat_bleu.png"), QSize(64, 64), QIcon::Normal, QIcon::Off);
	_icon_talk_off.addFile(QString::fromUtf8(":/messenger/resources/images/talk_gris.png"), QSize(64, 64), QIcon::Normal, QIcon::Off);
	_icon_talk_on.addFile(QString::fromUtf8(":/messenger/resources/images/talk_bleu.png"), QSize(64, 64), QIcon::Normal, QIcon::Off);
	_ui->chatButton->setIcon(_icon_chat_off);
	_ui->talkButton->setIcon(_icon_talk_off);
	startTimer(50);
}

Messenger::~Messenger()
{
	delete _ui;
}

void Messenger::attach()
{
}

void Messenger::detach()
{
}

QString Messenger::_make_message(const QString &sender, const QString &message)
{
	return sender + " : " + message;
}

void Messenger::_show_error(const QString &error)
{
	_ui->historyEdit->append(_make_message(CYMO_PRODUCT, error));	
}

void Messenger::_add_message(const QString &sender, const QString &message)
{
	if (_ui->playerBox->findText(sender) < 0)
		_ui->playerBox->addItem(sender);
	_ui->historyEdit->append(_make_message(sender, message));	
	if (World::instance()->net()->player_name() == sender && message == _ui->messageEdit->toPlainText()) {
		_ui->messageEdit->clear();
		_time_out -= 500;
	}
	show();
	activateWindow();
}

void Messenger::_add_receiver(const QString &name)
{
	int index = _ui->playerBox->findText(name);
	if (index < 0) {
		_ui->playerBox->addItem(name);
		index = _ui->playerBox->count()-1;
	}
	_ui->playerBox->setCurrentIndex(index);
	_ui->messageEdit->setFocus();
	show();
	activateWindow();
}

void Messenger::on_chatButton_clicked()
{
	if (_sendind_message)
		return;
	QString text = _ui->messageEdit->toPlainText();
	QString player = _ui->playerBox->currentText();
	player.simplified();
	if (!text.isEmpty() && !player.isEmpty()) {
		World *world = World::instance();
		const int player_id = world->net()->player_id(player);
		if (!world->chat()->write_to(text, NetGroupID(NetGroupID::NO_TYPE, player_id)))
			_show_error("Unable to send text");	
		else {
			_sendind_message = true;
			_ui->chatButton->setIcon(_icon_chat_on);
			_time_out = sys->elapsed_time() + 1000;
		}
	}
}

void Messenger::on_talkButton_clicked(bool clicked)
{
	_last_click_time = sys->elapsed_time();
	World *world = World::instance();	
	if (!world->voice()->is_talking()) {
		QString player = _ui->playerBox->currentText();
		player.simplified();
		if (!player.isEmpty()) {
			const int player_id = world->net()->player_id(player);
			world->voice()->start_talk_to(NetGroupID(NetGroupID::NO_TYPE, player_id));
			_ui->talkButton->setIcon(_icon_talk_on);
		}
	}
}

void Messenger::timerEvent(QTimerEvent *event)
{
	if (_time_out && sys->elapsed_time() >= _time_out) {
		_sendind_message = false;
		_ui->chatButton->setIcon(_icon_chat_off);
		_time_out = 0;
	}
	if (_last_click_time && sys->elapsed_time() - _last_click_time >= 200) {
		World *world = World::instance();	
		if (world->voice()->is_talking()) {
			world->voice()->stop_talk_to();
			_ui->talkButton->setIcon(_icon_talk_off);
		}
		_last_click_time = 0;
	}
}

bool Messenger::event(QEvent *event)
{
	switch (event->type()) {
	case WE_ACTIVE:
		{
			ActiveWidgetEvent *active_we = static_cast<ActiveWidgetEvent *>(event);
			if (active_we->action() == "add_message") {
				QString sender = World::instance()->net()->player_name(active_we->keys().value("from_peer_id").toInt());
				QString message = active_we->keys().value("text");
				if (!sender.isEmpty() && !message.isEmpty())
					_add_message(sender, message);
			}
			else if (active_we->action() == "add_receiver") {
				QString receiver = active_we->keys().value("receiver");
				if (!receiver.isEmpty())
					_add_receiver(receiver);
			}
		}
		break;
	default:
		return QWidget::event(event);
	}
	return true;
}