#include "test_server.h"

#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_server_data_transfer.h"
#include "cymo_net_server_data_stream.h"
#include "cymo_net_peer.h"

test_server::test_server(QWidget *parent, Qt::WFlags flags)
	: QMainWindow(parent, flags)
{
	ui.setupUi(this);
	net_game_master = CYMO::NetGameMaster::instance();
	//NetServerDataTransfer
	CYMO::NetClassGeneric<CYMO::NetServerDataTransfer> *net_stream_class = new CYMO::NetClassGeneric<CYMO::NetServerDataTransfer>;
	net_stream_class->register_method("get", &CYMO::NetServerDataTransfer::get);
	CYMO::NetServerClassFactory::instance()->register_class("NetStream", net_stream_class);
	//NetServerDataTransfer
	CYMO::NetClassGeneric<CYMO::NetServerDataStream> *net_data_stream_class = new CYMO::NetClassGeneric<CYMO::NetServerDataStream>;
	net_data_stream_class->register_method("get", &CYMO::NetServerDataStream::get);
	CYMO::NetServerClassFactory::instance()->register_class("NetDataStream", net_data_stream_class);
	base_time.start();
	last_time = 0;
	startTimer(10);
}

test_server::~test_server()
{

}

void test_server::log(const QString log_message)
{
	ui.memo->append(log_message);
}

void test_server::on_startButton_clicked(bool clicked)
{
	(void)clicked;
	if (net_game_master->start(ui.spinPort->value(), ui.spinMaxClients->value())) {
		log("Server started on port " + QString().number(ui.spinPort->value()) + " for " + 
		QString().number(ui.spinMaxClients->value()) + " clients");
	}
	else
		log("Server not started!");
}

void test_server::timerEvent(QTimerEvent *event)
{
	(void)event;
	int cur_time = base_time.elapsed();
	const int processed_message_count = CYMO::NetPeer::instance()->process();
	if (processed_message_count) {
		log("Server processed " + QString().number(processed_message_count) + " messages");
		last_time = cur_time;
	}
	else if (cur_time - last_time > 5000) {
		log("Server processed 0 message since " + 
		QString().number((cur_time - last_time) / 1000.0f, 'f', 1) + " s");
		last_time = cur_time;
	}
}
