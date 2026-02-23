//Gilles Cadet (April 2010)

#include "cymo_messenger3d.h"

#include "cymo_widget_controller.h"

#include "cymo_chat_service_interface.h"
#include "cymo_net_group_id.h"
#include "cymo_net_service_interface.h"
#include "cymo_world.h"
#include "cymo_world_ui.h"

#include "ui_cymo_messenger3d.h"

#include <QKeyEvent>

using namespace CYMO;

//Messenger3d

Messenger3d::Messenger3d() :
_ui(new Ui_Messenger3d),
_widget_controller(new WidgetController)
{		
	_ui->setupUi(this);
	_widget_controller->setup_widget(this);
}

Messenger3d::~Messenger3d()
{
	delete _widget_controller;
	delete _ui;	
}

void Messenger3d::attach()
{
}

void Messenger3d::detach()
{
}

void Messenger3d::on_closeButton_clicked()
{
	WorldUI::instance()->hide_widget(this);
}

bool  Messenger3d::_send()
{
	QString text = _ui->messageEdit->toPlainText().simplified();
	if (!text.isEmpty()) {
		NetGroupID group_id = World::instance()->net()->get_active_group("main");
		if (group_id != NetGroupID::UNDEFINED) {
			World::instance()->chat()->write_to(text, group_id);
			_ui->messageEdit->clear();
			return true;
		}
	}
	return false;
}

void Messenger3d::on_sendButton_clicked()
{
	if (_send())
		WorldUI::instance()->hide_widget(this);
}

QObject *Messenger3d::controller() 
{ 
	return _widget_controller; 
}

bool Messenger3d::event(QEvent *event)
{
	switch (event->type()) 
	{
	case QEvent::KeyPress:
		{
			QKeyEvent *key_event = static_cast<QKeyEvent *>(event);
			if (!(key_event->modifiers() & Qt::ControlModifier)) {
				int key = key_event->key();
				if (key == Qt::Key_Enter || key ==  Qt::Key_Return) {
					_send();
					WorldUI::instance()->hide_widget(this);
					event->setAccepted(true);
					return true;
				}
			}
		}
	default:
		return QWidget::event(event);
	}
	return true;
}