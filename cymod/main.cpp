//Gilles Cadet (October 2009)

#include "cymo_net_game_master.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_peer.h"
#include "cymo_net_server_data_stream.h"
#include "cymo_net_server_file_synchro.h"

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
	printf("%s\n", log_message.toAscii().data());
}

static int run(int port, int max_clients)
{
	QTime base_time;
	base_time.start();
	//prepare
	NetGameMaster *net_game_master = NetGameMaster::instance();
	NetServerClassFactory *class_factory = NetServerClassFactory::instance();
	//register NetServerDataStream as NetDataStream
	NetClassSpecific<NetServerDataStream> *data_stream_class = class_factory->create_class<NetServerDataStream>("NetDataStream");
	data_stream_class->register_callback("get", &NetServerDataStream::get);
	//register NetClientFileSynchro as NetFileSynchro
	NetClassSpecific<NetServerFileSynchro> *file_synchro_class = class_factory->create_class<NetServerFileSynchro>("NetFileSynchro");
	file_synchro_class->register_callback("get", &NetServerFileSynchro::get);
	//start listening
	if (net_game_master->start(port, max_clients))
		log("Server started on port " + QString().number(port) + " for " + QString().number(max_clients) + " clients");
	else {
		log("Error: server not started!");
		return 1;
	}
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
			net_game_master->peer()->sleep(1);		
		if (cur_time - last_time > 5000) {
			if (cumuled_processed_message_count) {
				log(QString().number(cumuled_processed_message_count) + " processed messages since " + QString().number((cur_time - last_time) / 1000.0f, 'f', 1) + " s");
				cumuled_processed_message_count = 0;
			}
			else 
				log("No message processed since " + QString().number((cur_time - last_time_processed) / 1000.0f, 'f', 1) + " s");
			log(net_game_master->peer()->get_stats());
			log("");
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
		log("cymod PORT MAX_CLIENTS OUTGOING_KBS_LIMIT\n");
		return 1;
	}
	qInstallMsgHandler(qtMessageHandler);
	return run(port, max_clients);	
}
