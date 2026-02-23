//Gilles Cadet (October 2009)

#include "cymo_net_game_master.h"

#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_peer.h"
#include "cymo_net_server_data_stream.h"
#include "cymo_net_server_file_synchro.h"
#include "cymo_net_server_group.h"
#include "cymo_net_server_messenger.h"
#include "cymo_net_server_replica.h"
#include "cymo_version.h"

#include <QtCore/QCoreApplication>
#include <QMutex>
#include <QMutexLocker>
#include <QTime>

#include <stdio.h>

QMutex mutex;

using namespace CYMO;

static void qtMessageHandler(QtMsgType type, const char* msg)
{	
	QMutexLocker l(&mutex);
	switch (type)
	{
	case QtDebugMsg: 
		printf("[QtDebug]: %s\n", msg); 
		break;
	case QtWarningMsg: 
		printf("[QtWarning]: %s\n", msg); 
		break;
	case QtCriticalMsg: 
		printf("[QtCritical]: %s\n", msg); 
		break;
	case QtFatalMsg: 
		printf("[QtFatal]: %s\n", msg); 
		break;
	}
}

static void log(const QString log_message)
{
	QMutexLocker l(&mutex);
	printf("[MASTER] %s\n", log_message.toAscii().data());
}

static int run(int port, int max_clients)
{
	QTime base_time;
	base_time.start();
	//prepare
	NetGameMaster *net_game_master = NetGameMaster::instance();
	NetServerClassFactory *class_factory = NetServerClassFactory::instance();
	//register NetServerMessenger as NetMessenger
	NetClassSpecific<CYMO::NetServerMessenger> *net_messenger_class = class_factory->create_class<NetServerMessenger>("NetMessenger");
	net_messenger_class->register_callback("close_voice_channel", &NetServerMessenger::close_voice_channel);
	net_messenger_class->register_callback("open_voice_channel", &NetServerMessenger::open_voice_channel);
	net_messenger_class->register_callback("send_text", &NetServerMessenger::send_text, NP_HIGH, NR_RELIABLE_ORDERED);
	net_messenger_class->register_callback("send_voice", &NetServerMessenger::send_voice, NP_HIGH, NR_UNRELIABLE);
	//register NetServerReplica as NetReplica
	NetClassSpecific<CYMO::NetServerReplica> *net_replica_class = class_factory->create_class<NetServerReplica>("NetReplica");
	net_replica_class->register_callback("dispatch", &NetServerReplica::dispatch);
	//register NetServerGroup as NetGroup
	NetClassSpecific<CYMO::NetServerGroup> *net_group_class = class_factory->create_class<NetServerGroup>("NetGroup");
	net_group_class->register_callback("subscribe", &NetServerGroup::subscribe, NP_HIGH, NR_RELIABLE_ORDERED);
	net_group_class->register_callback("join_group", &NetServerGroup::join_group, NP_HIGH, NR_RELIABLE_ORDERED);
	net_group_class->register_callback("quit_group", &NetServerGroup::quit_group, NP_HIGH, NR_RELIABLE_ORDERED);
	//start listening
	if (!net_game_master->startup(port, max_clients)) {
		log("Error: server not started!");
		return 1;
	}
	log("Server started on port " + qNum(port) + " for " + qNum(max_clients) + " clients");
	//infinite loop	
	int cumuled_processed_message_count = 0;
	int last_time = base_time.elapsed(), last_time_processed = base_time.elapsed();
	while (1) {
		int cur_time = base_time.elapsed();
		const int processed_message_count = net_game_master->process();
		if (processed_message_count) {
			last_time_processed = cur_time;
			cumuled_processed_message_count += processed_message_count;
		}
		else
			net_game_master->peer()->msleep(1);		
		if (cur_time - last_time > 5000) {
			if (cumuled_processed_message_count) {
				log(qNum(cumuled_processed_message_count) + " processed messages since " + QString().number((cur_time - last_time) / 1000.0f, 'f', 1) + " s");
				cumuled_processed_message_count = 0;
			}
			else 
				log("No message processed since " + QString().number((cur_time - last_time_processed) / 1000.0f, 'f', 1) + " s");
			log(net_game_master->peer()->get_stats());
			last_time = cur_time;
		}
	}
}

int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);	
	QStringList args = a.arguments();
	int port = 0, max_clients = 0;
	if (args.size() == 3) {
		port = args[1].toInt();
		max_clients = args[2].toInt();
	}
	if (!port || !max_clients) {
		log("cymom MASTER_PORT MAX_CLIENTS\n");
		return 1;
	}
	qInstallMsgHandler(qtMessageHandler);
	log("*** MASTER - " + QString(CYMO_TITLE) + " ***");
	return run(port, max_clients);	
}
