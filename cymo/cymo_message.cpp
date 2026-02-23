//Gilles Cadet (April 2010)

#include "cymo_message.h"

#include "cymo_game_ui_event.h"
#include "cymo_widget_controller.h"

#include "ui_cymo_Message.h"

using namespace CYMO;

//Message

Message::Message() :
_ui(new Ui_Message), 
_widget_controller(new WidgetController)
{		
	_ui->setupUi(this);
	_widget_controller->setup_widget(this);
	_ui->messageEdit->setAlignment(Qt::AlignCenter);
}

Message::~Message()
{
	delete _widget_controller;
	delete _ui;	
}

void Message::attach()
{
}

void Message::detach()
{
}

bool Message::event(QEvent *event)
{
	switch (event->type()) 
	{
	case WE_ACTIVE:
		{
			ActiveWidgetEvent *active_we = static_cast<ActiveWidgetEvent *>(event);
			if (active_we->action() == "set_message") {
				QString message = active_we->keys().value("text");
				_ui->messageEdit->setText(message);
				_widget_controller->touch();
			}
		}
		break;
	case QEvent::KeyPress:
		{

		}
		break;
	default:
		return QWidget::event(event);
	}
	return true;
}


QObject *Message::controller() 
{ 
	return _widget_controller; 
}