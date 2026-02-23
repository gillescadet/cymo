//Gilles Cadet (November 2009)

#include "cymo_event.h"
#include "cymo_event_manager.h"
#include "cymo_key_value_list.h"
#include "cymo_file_stream.h"
#include "cymo_media_clip.h"
#include "cymo_media_manager.h"
#include "cymo_net_client_messenger.h"
#include "cymo_net_client_data_stream.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_group_id.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_object.h"
#include "cymo_net_game_player.h"
#include "cymo_net_peer.h"
#include "cymo_service_manager.h"
#include "cymo_system.h"
#include "cymo_version.h"
#include "cymo_voice_service.h"

#include <QtCore/QCoreApplication>
#include <QMutex>

QMutex mutex;

using namespace CYMO;

static void qtMessageHandler(QtMsgType type, const char* msg)
{	
	QMutexLocker l(&mutex);
	switch (type)
	{
	case QtDebugMsg: 
		printf("[CORE_DEBUG] %s\n", msg); 
		break;
	case QtWarningMsg: 
		printf("[CORE_WARNING]: %s\n", msg); 
		break;
	case QtCriticalMsg: 
		printf("[CORE_CRITICAL]: %s\n", msg); 
		break;
	case QtFatalMsg: 
		printf("[CORE_FATAL]: %s\n", msg); 
		break;
	}
}

static void log(const QString log_message)
{
	QMutexLocker l(&mutex);
	printf("[ROBOT] %s\n", log_message.toAscii().data());
}

int run(const QString &master_ip, int master_port)
{
	int sleep_time = 5;
	bool talk_started = false;
	bool use_playback = false;
	//prepare
	NetGamePlayer *net_game_player = NetGamePlayer::instance();
	NetClientClassFactory *class_factory = NetClientClassFactory::instance();
	//NetClientDataStream
	NetClassSpecific<NetClientDataStream> *net_data_stream_class = class_factory->create_class<NetClientDataStream>("NetDataStream");
	net_data_stream_class->register_callback("on_new_block", &NetClientDataStream::on_new_block, NP_HIGH, NR_RELIABLE);
	//NetClientMessenger
	NetClassSpecific<NetClientMessenger> *net_messenger_class = class_factory->create_class<NetClientMessenger>("NetMessenger");
	net_messenger_class->register_callback("on_recv_text", &NetClientMessenger::on_recv_text, NP_HIGH, NR_RELIABLE_ORDERED);
	net_messenger_class->register_callback("on_recv_voice", &NetClientMessenger::on_recv_voice, NP_HIGH, NR_UNRELIABLE);
	//EventManager
	EventManager *_event_manager = EventManager::instance();	
	EventType event_new_player_type, event_delete_player_type, event_talk_type;
	//start
	if (!net_game_player->startup()) {
		log("Error: robot not started!");
		return 1;
	}
	//MediaClip
	MediaClip *audio_clip = MediaManager::instance()->create_media_clip("OGG", true, false);
	FileStream *audio_file_stream = NULL;
	if (!audio_clip) {
		log("Unable to create audio clip");
	}
	//connect
	bool connected = false;
	if (!net_game_player->connect(master_ip, master_port, "robot (#%1)")) {
		log("Error: server can not connect to master!");
		return 1;
	}
	log("Robot try to connect to master");
	NetClientMessenger *net_messenger = NULL;
	Service *voice_service = NULL;
	VoiceServiceInterface *voice_interface = NULL;
	//infinite loop	
	int last_loop_time = sys->elapsed_time();
	int last_trace_time = sys->elapsed_time();
	int to_peer_id = -1;
	QStringList player_names;
	while (1) {
		const int cur_time = sys->elapsed_time();
		const int delay = cur_time - last_loop_time;
		last_loop_time = cur_time;
		//process keyboard events
		if (sys->kbhit()) {
			const char key = sys->getch();
			switch (key) 
			{			
			case ' ':
				if (!voice_service || !voice_service->is_started())
					log("Voice service not started");
				else {
					talk_started = !talk_started;
					if (talk_started) {
						voice_interface->start_talk_to(NetGroupID(NetGroupID::NO_TYPE, to_peer_id), false, use_playback);
						log("Start talk");
					}
					else {
						voice_interface->stop_talk_to();
						log("Stop talk");
					}
				}
				break;
			case 'h':
				log("Commands: ");
				log("    [space] -> Start/Stop talk");
				log("        [h] -> Help");
				log("        [l] -> List all player names");
				log("        [o] -> Open a media clip for playback");
				log("        [p] -> Use playback/Use microphone");
				log("        [s] -> Change sleep time");
				log("        [t] -> Change talker");
				log("        [q] -> Quit");
				break;
			case 'l':
				{
					log("Channels: ");
					log("    #0 -> broadcast to all players (except me)");
					const int me_id = NetPeer::instance()->get_peer_id();
					for (int i = 0; i < player_names.size(); i++) {
						const int peer_id = NetPeer::instance()->get_peer_id(player_names[i]);
						QString me(peer_id == me_id ? "M" : " ");
						QString talker(peer_id == to_peer_id ? "T" : " ");
						log(" " + me + talker + " #" + qNum(peer_id) + " -> " + player_names[i]);
					}
				}
				break;
			case 'o':
				if (audio_clip && voice_service) {
					if (talk_started) {
						voice_interface->stop_talk_to();
						log("Stop talk");
						talk_started = false;
					}
					use_playback = false;
					char file_name[256];
					printf("\nOpen OGG file\n>");
					gets(file_name);
					if (audio_file_stream)
						delete audio_file_stream;
					audio_file_stream = new FileStream(QString(file_name));
					if (!audio_file_stream->open())
						log("Unable to open " + QString(file_name));
					else {
						audio_clip->initialise(audio_file_stream, 0.25, voice_interface->frame_size());
						voice_interface->set_audio_clip(audio_clip);
						log("Audio clip is ready to playback");
					}
				}
				break;
			case 'p':				
				use_playback = !use_playback;
				if (use_playback)
					log("Use playback");
				else
					log("Use microphone");
				if (talk_started) {
					voice_interface->stop_talk_to();
					voice_interface->start_talk_to(NetGroupID(NetGroupID::NO_TYPE, to_peer_id), false, use_playback);
				}
				break;
			case 'q': 
				log("Quit");
				if (voice_service) {
					voice_service->stop();
					ServiceManager::instance()->destroy_service(voice_service);
				}
				exit(1); 
				break;
			case 's':
				{
					char str_sleep_time[256];
					printf("\nSleep time (in ms)\n>");
					gets(str_sleep_time);
					if (str_sleep_time[0]) {
						sleep_time = QString(str_sleep_time).toInt();
						log("Change sleep time to " + qNum(sleep_time) + " ms");
					}
				}
				break;
			case 't':
				{
					char str_talker_id[256];
					printf("\nNew talker ID\n>");
					gets(str_talker_id);
					if (str_talker_id[0]) {
						int talker_id = QString(str_talker_id).toInt();
						QString peer_name = NetPeer::instance()->get_peer_name(talker_id);
						if (talker_id && peer_name.isEmpty())
							log("Not valid talker ID");
						else {
							if (talker_id)
								log("Change to " + peer_name);
							else
								log("Change to all");
							to_peer_id = talker_id;
							if (talk_started) {
								voice_interface->stop_talk_to();
								voice_interface->start_talk_to(to_peer_id, false, use_playback);
							}
						}
					}
				}
				break;
			default:
				log("No action defined for \"" + QString(key) + "\"");
				break;
			}
		}
		//process net events		
		const int processed_message_count = net_game_player->process();
		if (processed_message_count) {
			if (!connected && net_game_player->is_connected()) {
				log("Robot connected to " +  master_ip + " on port " + qNum(master_port));
				log("Press 'h' for help");
				to_peer_id = NetPeer::instance()->get_peer_id();
				//NetMessenger
				NetHandle *nh = NetClientHandleFactory::instance()->create_handle("cymo://master/messenger?class=NetMessenger");
				net_messenger = static_cast<NetClientMessenger *>(nh->object());
				if (!net_messenger) {
					NetClientHandleFactory::instance()->destroy_handle(nh);
					log("Unable to create NetClientMessenger");
				}
				else {			
					event_new_player_type = EventManager::instance()->get_type("new_player");
					event_delete_player_type = EventManager::instance()->get_type("delete_player");
					event_talk_type = EventManager::instance()->get_type("talk");
					//VoiceService
					voice_service = static_cast<VoiceService *>(ServiceManager::instance()->create_service("VOICE"));
					if (!voice_service)
						log("Unable to create voice service");
					else {
						KeyValueList params;
						params.insert("codec", "SPEEX");
						params.insert("rate", qNum(16000));
						params.insert("channel_count", qNum(1));
						params.insert("sample_size", qNum(2));
						params.insert("messenger_class", net_messenger_class->name());
						params.insert("messenger_object", net_messenger->name());
						if (voice_service->initialise(params)) {
							log("Voice service initialised");
							voice_service->start();
							voice_interface = static_cast<VoiceServiceInterface *>(voice_service->service_interface());
						}
						else
							log("Unable to initialise voice service");
					}
				}
				connected = true;
			}
		}				
		//process game events
		Event *event;
		while (event = _event_manager->dequeue_event()) {						
			if (event->type() == event_new_player_type)
				player_names.append(event->params().value("name"));
			else if (event->type() == event_delete_player_type)
				player_names.removeOne(event->params().value("name"));
			else if (event->type() == event_talk_type) {
				if (voice_service && voice_service->is_started())
					voice_service->event(event);
			}
			_event_manager->destroy_event(event);
		}		
		//update services
		if (voice_service && voice_service->is_started())
			voice_service->update(delay * 0.001f);
		//do a little sleep
		net_game_player->peer()->msleep(sleep_time);		
		//trace
		if (cur_time - last_trace_time > 1000) {
			if (voice_service) {
				KeyValueList stats;
				voice_service->get_statistics(stats);
				stats._debug("Statistics");
			}
			last_trace_time = cur_time;
		}
	}
}

int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);
	QStringList args = a.arguments();
	QString master_ip;
	int master_port = 0;
	if (args.size() == 3) {		
		master_ip = args[1];
		master_port = args[2].toInt();
	}
	if (master_ip.isEmpty() || !master_port) {
		log("cymor MASTER_IP MASTER_PORT\n");
		return 1;
	}
	qInstallMsgHandler(qtMessageHandler);
	log("*** ROBOT ***");
	return run(master_ip, master_port);
}
