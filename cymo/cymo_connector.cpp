//Gilles Cadet (October 2009)

#include "cymo_connector.h"

#include "cymo_net_service_interface.h"
#include "cymo_system.h"
#include "cymo_world.h"

#include "ui_cymo_connector.h"

using namespace CYMO;

//Connector

Connector::Connector() :
_ui(new Ui_Connector),
_world(World::instance()),
_connected_to_master(false),
_connected_to_streamer(false)
{
	_ui->setupUi(this);
}

Connector::~Connector()
{
	delete _ui;
}


void Connector::attach()
{
}

void Connector::detach()
{
}

void Connector::on_connectButton_clicked()
{
	if (_world->net()->connect(_ui->serverBox->currentText(), _ui->portBox->value(), _ui->loginEdit->text()))  {
		_ui->logEdit->append("Start connexion...");
		_start_time = sys->elapsed_time();
		_timer_id = startTimer(100);
	}
	else
		_ui->logEdit->append("Error: not connected");
}

void Connector::timerEvent(QTimerEvent *event)
{
	if (!_connected_to_master && _world->net()->is_connected("master")) {
		_ui->logEdit->append("Connexion to MASTER accepted: " + qNum(sys->elapsed_time() - _start_time) + " ms");
		_connected_to_master = true;
	}
	if (!_connected_to_streamer && _world->net()->is_connected("streamer")) {
		_ui->logEdit->append("Connexion to STREAMER accepted: " + qNum(sys->elapsed_time() - _start_time) + " ms");
		_connected_to_streamer = true;
	}
	if (_connected_to_master && _connected_to_streamer)
		killTimer(_timer_id);
}

bool Connector::event(QEvent *event)
{
	switch (event->type()) {
	default:
		return QWidget::event(event);
	}
	return true;
}