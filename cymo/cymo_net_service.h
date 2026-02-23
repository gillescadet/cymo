//Gilles Cadet (December 2009)

#ifndef CYMO_NET_SERVICE
#define CYMO_NET_SERVICE

#include "cymo_precompiler.h"

#include "cymo_event.h"
#include "cymo_net_service_interface.h"
#include "cymo_service.h"

#include <QHash>
#include <QSet>

//#define DEBUG_CYMO_SERVICE_SERVICE_STATS

namespace CYMO
{
	
	class NetGamePlayer;
	class NetServiceWrapper;

	//NetService
	class NetService : public Service, public NetServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		NetServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:
		NetService(const QString &name);
		virtual ~NetService();

	private: //overriden from NetServiceInterface
		bool connect(QString server_name, int server_port, QString login);
		int get_group_type(QString type_name = "main");
		NetGroupID get_active_group(QString type_name = "main");
		int global_midnight_time();
		bool is_connected(QString server = "master");
		int player_id(QString name = "");
		QString player_name(int id = -1);		

	private:
		void _clear();

	private:		
		NetServiceWrapper *_wrapper;
		bool _master_connected;
		QSet<QString> _connected_servers;
		QHash<int, QString> _player_names;
		bool _initialised;
		bool _started;
		EventManager *_event_manager;
		EventType _event_connected;
		EventType _event_main_group_add;
		EventType _event_main_group_del;
		EventType _event_main_group_open;
		EventType _event_main_group_close;	
		NetGamePlayer *_net_player;		
		int _processed_message_count;	
#ifdef DEBUG_CYMO_SERVICE_SERVICE_STATS
		bool _stat_widget_created;
		float _last_stat_update;
		int _update_count;
#endif
		int _main_peer_id;
		NetGroupID _main_group_id;

		friend class ServiceManagerWorldPlugin;
		friend class NetServiceInterfaceObject;
	};

}


#endif //CYMO_NET_SERVICE