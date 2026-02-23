//Gilles Cadet (March 2010)

#ifndef CYMO_DOOR_SERVICE_H
#define CYMO_DOOR_SERVICE_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreVector3.h>
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_door_service_interface.h"
#include "cymo_service.h"

#include <QHash>
#include <QSize>

namespace CYMO
{

	class DoorServiceWrapper;
	class ReplicaServiceInterface;

	//DoorService
	class DoorService : public Service, public DoorServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		DoorServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:			
		DoorService(const QString &name);
		virtual ~DoorService();

	private: //overriden from DoorServiceInterface	
		Door *create_door(Ogre::Entity *entity, QString animation, float opening_distance, float closing_time);		
		void destroy_door(Ogre::Entity *entity);
		void set_head_position(Ogre::Vector3 position);

	private:
		void _clear();

	private:		
		DoorServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		bool _position_defined;
		QHash<Ogre::Entity *, Door *> _doors;
		Ogre::Vector3 _head_position;
		friend class ServiceManagerWorldPlugin;
		ReplicaServiceInterface *_replica_service_interface;
	};

}

#endif //CYMO_DOOR_SERVICE_H