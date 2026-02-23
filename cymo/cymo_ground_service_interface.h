//Gilles Cadet (March 2010)

#ifndef CYMO_GROUND_SERVICE_INTERFACE_H
#define CYMO_GROUND_SERVICE_INTERFACE_H

#include "cymo_precompiler.h"

#include "cymo_service.h"

namespace Ogre
{
	class Entity;
	class Vector3;
}

namespace CYMO
{

	class Checkpoint;
	class Ground;
	class Navigation;
	class Zone;

	//GroundServiceInterface
	class GroundServiceInterface : public ServiceInterface
	{
	public:
		virtual Ground *add_ground(Ground *ground) = 0;		
		virtual Ogre::Vector3 clamp_to_ground(Ogre::Vector3 position) = 0;
		virtual Checkpoint *create_checkpoint(QString name, QString scene, QString zone, Ogre::Vector3 position, float radius) = 0;
		virtual Ground *create_ground_entity(QString name, QString scene, Ogre::Entity *entity) = 0;
		virtual Navigation *create_navigation_entity(QString name, QString scene, Ogre::Entity *entity) = 0;		
		virtual bool is_ground(Ogre::Entity *entity) = 0;
		virtual bool is_walkable_point(Ogre::Vector3 position) = 0;
		virtual Checkpoint *get_checkpoint_by_point(QString name, Ogre::Vector3 point) = 0;		
		virtual Checkpoint *get_checkpoint_by_scene(QString name, QString scene) = 0;		
		virtual Navigation *get_navigation_by_point(QString name, Ogre::Vector3 point) = 0;
		virtual Navigation *get_navigation_by_scene(QString name, QString scene) = 0;
		virtual Zone *get_zone(Ogre::Vector3 point) = 0;
		virtual void remove_ground(QString name) = 0;		
		virtual void remove_navigation(QString name, QString scene) = 0;
		virtual void set_min_altitude(float min_altitude) = 0;
	};

}

#endif //CYMO_GROUND_SERVICE_INTERFACE_H
