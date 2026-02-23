//Gilles Cadet (March 2010)

#ifndef CYMO_ACTOR_SERVICE_H
#define CYMO_ACTOR_SERVICE_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreVector3.h>
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_actor_service_interface.h"
#include "cymo_net_group_id.h"
#include "cymo_service.h"

#include <QHash>
#include <QSize>
#include <QVector>

namespace CYMO
{

	class ActorFactory;
	class ActorItem;
	class ActorServiceWrapper;
	class GroupItem;

	//ActorService
	class ActorService : public Service, public ActorServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		ActorServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:			
		ActorService(const QString &name);
		virtual ~ActorService();

	private: //overriden from ActorServiceInterface			
		Actor *create_actor(QString name, bool master, QString model = "bob");
		Actor *create_actor(QString name, bool master, const QStringList mesh_names, const KeyValueList material_names, float elevation = 0.0f, float scale_factor = 1.0f);
		ActorMotion *create_motion(Actor *actor, QString name, ActorMotion *parent = NULL);
		void destroy_actor(QString name);
		void destroy_motion(ActorMotion *motion);
		Actor *get_actor(QString name);
		int get_actor_count();
		Actor *get_main_actor();
		void set_ghost_mode(bool ghost_mode);

	private:
		void _add_actor(QString name, bool master, Actor *actor);
		void _clear();
		void _create_item();
		void _join_group(NetGroupID group_id);
		void _quit_group(NetGroupID group_id);

	private:		
		ActorServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		QHash<QString, ActorItem *> _actors;
		ActorFactory *_actor_factory;
		QVector<ActorItem *> _items;
		ActorItem *_main_actor;
		int _main_peer_id;
		int _main_group_type;
		bool _group_updated;
		GroupItem *_main_group_item;
		QHash<NetGroupID, GroupItem *> _group_items;
		QHash<QString, FILE *> _trace_files;
		float _trace_time;
		float _check_distance_time;
		
		friend class ActorItem;
		friend class GroupItem;
		friend class ServiceManagerWorldPlugin;
	};

}

#endif //CYMO_ACTOR_SERVICE_H