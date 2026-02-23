#include "test_client.h"

#include "data_transfer.h"
#include "data_stream.h"
#include "data_file_synchro.h"

#include "cymo_key_value_list.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_client_data_transfer.h"
#include "cymo_net_client_data_stream.h"
#include "cymo_net_client_file_synchro.h"
#include "cymo_net_client_group.h"
#include "cymo_net_client_messenger.h"
#include "cymo_net_client_remote_file.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_event.h"
#include "cymo_event_manager.h"
#include "cymo_licence_manager.h"
#include "cymo_net_priority.h"
#include "cymo_system.h"

#include <QtDebug>

CYMO::NetClassSpecific<CYMO::NetClientDataTransfer> *net_stream_class;

test_client::test_client(QWidget *parent, Qt::WFlags flags)
: QMainWindow(parent, flags)
{
	ui.setupUi(this);
	net_game_player = CYMO::NetGamePlayer::instance();

	//NetClientDataTransfer
	CYMO::NetClassSpecific<CYMO::NetClientDataTransfer> *net_stream_class = CYMO::NetClientClassFactory::instance()->create_class<CYMO::NetClientDataTransfer>("NetStream");
	net_stream_class->register_callback("on_new_block", &CYMO::NetClientDataTransfer::on_new_block);	

	//NetClientDataStream
	CYMO::NetClassSpecific<CYMO::NetClientDataStream> *net_data_stream_class = CYMO::NetClientClassFactory::instance()->create_class<CYMO::NetClientDataStream>("NetDataStream");
	net_data_stream_class->register_callback("on_new_block", &CYMO::NetClientDataStream::on_new_block, CYMO::NP_HIGH, CYMO::NR_RELIABLE);
	
	//NetClientFileSynchro
	CYMO::NetClassSpecific<CYMO::NetClientFileSynchro> *net_file_synchro_class = CYMO::NetClientClassFactory::instance()->create_class<CYMO::NetClientFileSynchro>("NetFileSynchro");
	net_file_synchro_class->register_callback("on_checksum", &CYMO::NetClientFileSynchro::on_checksum);
	net_file_synchro_class->register_callback("on_new_block", &CYMO::NetClientFileSynchro::on_new_block, CYMO::NP_HIGH, CYMO::NR_RELIABLE);

	//NetClientMessenger
	CYMO::NetClassSpecific<CYMO::NetClientMessenger> *net_messenger_class = CYMO::NetClientClassFactory::instance()->create_class<CYMO::NetClientMessenger>("NetMessenger");
	net_messenger_class->register_callback("on_recv_text", &CYMO::NetClientMessenger::on_recv_text, CYMO::NP_HIGH, CYMO::NR_RELIABLE_ORDERED);
	net_messenger_class->register_callback("on_recv_voice", &CYMO::NetClientMessenger::on_recv_voice, CYMO::NP_HIGH, CYMO::NR_UNRELIABLE);

	//NetClientRemoteFile
	CYMO::NetClassSpecific<CYMO::NetClientRemoteFile> *net_remote_file_class = CYMO::NetClientClassFactory::instance()->create_class<CYMO::NetClientRemoteFile>("NetRemoteFile");
	net_remote_file_class->register_callback("on_checksum", &CYMO::NetClientFileSynchro::on_checksum);
	net_remote_file_class->register_callback("on_new_block", &CYMO::NetClientFileSynchro::on_new_block, CYMO::NP_HIGH, CYMO::NR_RELIABLE);

	//NetClientGroup
	CYMO::NetClassSpecific<CYMO::NetClientGroup> *net_group_class = CYMO::NetClientClassFactory::instance()->create_class<CYMO::NetClientGroup>("NetGroup");
	net_group_class->register_callback("on_create_group", &CYMO::NetClientGroup::on_create_group, CYMO::NP_HIGH, CYMO::NR_RELIABLE_ORDERED);
	net_group_class->register_callback("on_join_group", &CYMO::NetClientGroup::on_join_group, CYMO::NP_HIGH, CYMO::NR_RELIABLE_ORDERED);
	net_group_class->register_callback("on_quit_group", &CYMO::NetClientGroup::on_quit_group, CYMO::NP_HIGH, CYMO::NR_RELIABLE_ORDERED);
	net_group_class->register_callback("on_remove_peer", &CYMO::NetClientGroup::on_remove_peer, CYMO::NP_HIGH, CYMO::NR_RELIABLE_ORDERED);
	net_group_class->register_callback("on_synchronise_type", &CYMO::NetClientGroup::on_synchronise_type, CYMO::NP_HIGH, CYMO::NR_RELIABLE_ORDERED);

	base_time.start();
	last_time = 0;
	startTimer(10);	
}

test_client::~test_client()
{

}

void test_client::on_connectButton_clicked(bool clicked)
{
	if (!net_game_player->startup())
		log("Error: could start client!");
	else {
		if (net_game_player->connect(ui.ipBox->currentText(), ui.spinPort->value(), "TestGroup"))
			log("Try to connect to " +  ui.ipBox->currentText() + " on port " + qNum(ui.spinPort->value()));
		else
			log("Client not connected!");
	}
}

void test_client::on_createButton_clicked(bool clicked)
{
	CYMO::NetPriority np;
	if (ui.lowButton->isChecked()) np = CYMO::NP_LOW;
	else if (ui.mediumButton->isChecked()) np = CYMO::NP_MEDIUM;
	else np = CYMO::NP_HIGH;
	CYMO::NetHandle *nh = CYMO::NetClientHandleFactory::instance()->create_handle(ui.resBox->currentText());
	if (!nh) {
		log("Error: Handle not created!");
		return;
	}
	log("Handle created: " + ui.resBox->currentText());
#if 0
	CYMO::NetClientDataTransfer *data_transfer = dynamic_cast<CYMO::NetClientDataTransfer *>(nh->object());
	if (data_transfer) {
		DataTransfer *df_form = new DataTransfer(data_transfer);
		df_form->show();		
	}
#elif 0
	CYMO::NetClientDataStream *data_stream = dynamic_cast<CYMO::NetClientDataStream *>(nh->object());
	if (data_stream) {
		DataStreamWidget *df_form = new DataStreamWidget(data_stream);
		df_form->show();		
	}
#endif
	CYMO::NetClientFileSynchro *file_synchro = dynamic_cast<CYMO::NetClientFileSynchro *>(nh->object());
	if (file_synchro) {
		FileSynchroWidget *df_form = new FileSynchroWidget(file_synchro);
		df_form->show();		
	}
}

void test_client::on_destroyButton_clicked(bool clicked)
{
	CYMO::NetHandle *nh = CYMO::NetClientHandleFactory::instance()->get_first_handle();
	if (nh) CYMO::NetClientHandleFactory::instance()->destroy_handle(nh);
}

void test_client::on_statButton_clicked(bool clicked)
{
	log(net_game_player->peer()->get_stats());
}

void test_client::log(const QString log_message)
{
	ui.memo->append(log_message);
}

void test_client::timerEvent(QTimerEvent *event)
{
	int cur_time = base_time.elapsed();
	const int processed_message_count = net_game_player->process();
	if (processed_message_count) {
		log("Client processed " + qNum(processed_message_count) + " messages");
		log("Server time: " + qNum(CYMO::NetPeer::instance()->midnight_time()) + " ms");
		last_time = cur_time;
	}
#if 0
	else if (cur_time - last_time > 5000) {
		log("Client processed 0 message since " + 
		qNum((cur_time - last_time) / 1000.0f, 'f', 1) + " s");
		last_time = cur_time;
	}
#endif
	CYMO::Event *game_event;
	CYMO::EventManager *net_event_manager = CYMO::EventManager::instance();
	while (game_event = net_event_manager->dequeue_event()) { //process all net events
#if 0
		qDebug() << "Event #" + qNum(game_event->time()) + 
			", action" + game_event->action() + 
			", type " + game_event->type() + 
			", params " + game_event->params().to_string();
#else
		emit on_net_event(game_event);
#endif
		net_event_manager->destroy_event(game_event);
	}
}

void test_client::on_testButton_clicked(bool clicked)
{
#if 0
	CYMO::KeyValueList params1;
	params1.insert("key1", "value1");
	params1.insert("key22", "value22");
	params1.insert("key333", "value333");
	params1.insert("key44", "value44");
	params1.insert("key5", "value5");
	QByteArray data = params1.to_data();
	CYMO::KeyValueList params2;
	params2.from_data(data);
	log(params1.to_string());
	log(params2.to_string());
#endif
#if 0
	QVector<QString> mac_addresses = CYMO::LicenceManager::instance()->get_mac_addresses();
	for (int i = 0; i < mac_addresses.size(); i++)
		log("Mac address: " + mac_addresses[i]);
#endif
#if 0
	QByteArray key = CYMO::LicenceManager::instance()->encode_key(QDate::currentDate().addDays(30), 2, "first");
	log("Key: " + key);
	CYMO::LicenceManager::instance()->decode_key(key);
#endif
	CYMO::LicenceManager::instance()->print();
}