//Gilles Cadet (April 2010)

#ifndef CYMO_GROUP_SERVICE_H
#define CYMO_GROUP_SERVICE_H

#include "cymo_core.h"

#include "cymo_event.h"
#include "cymo_key_value_list.h"
#include "cymo_group_service_interface.h"
#include "cymo_service.h"

#include <QStringList>

namespace CYMO
{

	class GroupServiceWrapper;
	class Event;
	class NetClientGroup;
	class NetGroupManager;

	//GroupService
	class CYMO_CORE_API GroupService : public Service, public GroupServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *game_event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		GroupServiceInterface *service_interface();
		void start();
		void stop();		
		void update(float elapsed_time);				

	private:
		GroupService(const QString &name);
		virtual ~GroupService();

	private: //overriden from GroupServiceInterface				
		QVector<NetGroupID> get_active_groups(int group_type);
		QVector<int> get_active_types();
		NetGroup *get_attached_group(int type, int peer_id);
		NetGroup *get_group(NetGroupID group_id);		
		bool join_group(NetGroupID group_id);
		bool quit_group(NetGroupID group_id);
		bool subscribe(int group_type);		

	private:
		void _clear();

	private:
		GroupServiceWrapper *_wrapper;
		EventType _event_type_join_group;
		EventType _event_type_quit_group;
		EventType _event_type_group_update;
		bool _initialised;
		bool _started;
		NetClientGroup *_net_group;
		int _peer_id;
		NetGroupManager *_group_manager;

		friend class ServiceManager;
		friend class GroupServiceInterfaceObject;
	};
}

#endif //CYMO_GROUP_SERVICE_H