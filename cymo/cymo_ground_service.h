//Gilles Cadet (March 2010)

#ifndef CYMO_GROUND_SERVICE_H
#define CYMO_GROUND_SERVICE_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreVector3.h>
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_ground_service_interface.h"
#include "cymo_service.h"

#include <QHash>
#include <QSize>

namespace CYMO
{

	class GroundServiceWrapper;
	class Ground;
	class Navigation;

	//GroundService
	class GroundService : public Service, public GroundServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		GroundServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:			
		GroundService(const QString &name);
		virtual ~GroundService();

	private: //overriden from GroundServiceInterface			
		Ground *add_ground(Ground *ground);		
		Checkpoint *create_checkpoint(QString name, QString scene, QString zone, Ogre::Vector3 position, float radius);
		Ground *create_ground_entity(QString name, QString scene, Ogre::Entity *entity);				
		Navigation *create_navigation_entity(QString name, QString scene, Ogre::Entity *entity);						
		Ogre::Vector3 clamp_to_ground(Ogre::Vector3 position);
		bool is_ground(Ogre::Entity *entity);
		bool is_walkable_point(Ogre::Vector3 position);
		Checkpoint *get_checkpoint_by_point(QString name, Ogre::Vector3 point);
		Checkpoint *get_checkpoint_by_scene(QString name, QString scene);
		Navigation *get_navigation_by_point(QString name, Ogre::Vector3 point);
		Navigation *get_navigation_by_scene(QString name, QString scene);
		Zone *get_zone(Ogre::Vector3 point);		
		void remove_ground(QString name);		
		void remove_navigation(QString name, QString scene);				
		void set_min_altitude(float min_altitude);

	private:
		void _clear();
		float _nearest_scene(const Ogre::Vector3 &point, QString &scene);

	private:		
		GroundServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		bool _position_defined;
		QHash<QString, Ground *> _grounds;
		QHash<QString, Navigation *> _navigations;
		QHash<Ogre::Entity *, Ground *> _entities;
		QHash<QString, Checkpoint *> _checkpoints;
		float _min_altitude;
		friend class ServiceManagerWorldPlugin;
	};

}

#endif //CYMO_GROUND_SERVICE_H