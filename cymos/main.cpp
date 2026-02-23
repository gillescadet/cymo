//Gilles Cadet (November 2009)

#include "cymo_net_game_streamer.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_peer.h"
#include "cymo_net_server_data_stream.h"
#include "cymo_net_server_file_synchro.h"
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
	printf("[STREAMER] %s\n", log_message.toAscii().data());
}

static int run(int streamer_port, int max_clients, const QString &master_ip, int master_port)
{
	QTime base_time;
	base_time.start();
	//prepare
	NetGameStreamer *net_game_streamer = NetGameStreamer::instance();
	NetServerClassFactory *class_factory = NetServerClassFactory::instance();
	//register NetServerDataStream as NetDataStream
	NetClassSpecific<NetServerDataStream> *data_stream_class = class_factory->create_class<NetServerDataStream>("NetDataStream");
	data_stream_class->register_callback("get", &NetServerDataStream::get);
	//register NetServerFileSynchro as NetFileSynchro
	NetClassSpecific<NetServerFileSynchro> *file_synchro_class = class_factory->create_class<NetServerFileSynchro>("NetFileSynchro");
	file_synchro_class->register_callback("get", &NetServerFileSynchro::get);
	//register NetServerFileSynchro as NetRemoteFile
	NetClassSpecific<NetServerFileSynchro> *remote_file_class = class_factory->create_class<NetServerFileSynchro>("NetRemoteFile");
	remote_file_class->register_callback("get", &NetServerFileSynchro::get);
	//start listening
	if (!net_game_streamer->startup(streamer_port, max_clients)) {
		log("Error: server not started!");
		return 1;
	}
	log("Server started on port " + qNum(streamer_port) + " for " + qNum(max_clients) + " clients");
	//connect
	bool connected = false;
	if (!net_game_streamer->connect(master_ip, master_port)) {
		log("Error: server can not connect to master!");
		return 1;
	}
	//infinite loop	
	int cumuled_processed_message_count = 0;
	int last_time = base_time.elapsed(), last_time_processed = base_time.elapsed();
	while (1) {
		int cur_time = base_time.elapsed();
		const int processed_message_count = net_game_streamer->process();
		if (processed_message_count) {
			last_time_processed = cur_time;
			cumuled_processed_message_count += processed_message_count;
			if (!connected && net_game_streamer->is_connected()) {
				log("Server connected to " +  master_ip + " on port " + qNum(master_port));
				connected = true;
			}
		}
		else
			net_game_streamer->peer()->msleep(1);		
		if (cur_time - last_time > 5000) {
			if (cumuled_processed_message_count) {
				log(qNum(cumuled_processed_message_count) + " processed messages since " + QString().number((cur_time - last_time) / 1000.0f, 'f', 1) + " s");
				cumuled_processed_message_count = 0;
			}
			else 
				log("No message processed since " + QString().number((cur_time - last_time_processed) / 1000.0f, 'f', 1) + " s");
			if (connected)
				log(net_game_streamer->peer()->get_stats());
			last_time = cur_time;
		}
	}
}

int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);	
	QStringList args = a.arguments();
	QString master_ip;
	int master_port = 0, streamer_port = 0, max_clients = 0;
	if (args.size() == 5) {		
		streamer_port = args[1].toInt();
		max_clients = args[2].toInt();
		master_ip = args[3];
		master_port = args[4].toInt();
	}
	if (!streamer_port || !max_clients || master_ip.isEmpty() || ! master_port) {
		log("cymom STREAMER_PORT MAX_CLIENTS MASTER_IP MASTER_PORT\n");
		return 1;
	}
	qInstallMsgHandler(qtMessageHandler);
	log("*** STREAMER - " + QString(CYMO_TITLE) + " ***");
	return run(streamer_port, max_clients, master_ip, master_port);	
}
