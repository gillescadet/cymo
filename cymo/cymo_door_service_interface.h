//Gilles Cadet (March 2010)

#ifndef CYMO_DOOR_SERVICE_INTERFACE_H
#define CYMO_DOOR_SERVICE_INTERFACE_H

#include "cymo_precompiler.h"

#include "cymo_service.h"

#include <QPoint>

namespace Ogre
{
	class Entity;
	class Vector3;
}

namespace CYMO
{

	class Door;

	//DoorServiceInterface
	class DoorServiceInterface : public ServiceInterface
	{
	public:
		virtual Door *create_door(Ogre::Entity *entity, QString animation, float opening_distance, float closing_time) = 0;
		virtual void destroy_door(Ogre::Entity *entity) = 0;
		virtual void set_head_position(Ogre::Vector3 position) = 0;
	};

}

#endif //CYMO_DOOR_SERVICE_INTERFACE_H
