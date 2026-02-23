//Gilles Cadet (March 2010)

#ifndef CYMO_ROBOT_SERVICE_INTERFACE_H
#define CYMO_ROBOT_SERVICE_INTERFACE_H

#include "cymo_precompiler.h"

#include "cymo_service.h"

#include <QSize>

namespace CYMO
{

	class Robot;

	//RobotServiceInterface
	class RobotServiceInterface : public ServiceInterface
	{
	public:
		virtual Robot *create_robot(Ogre::Entity *entity) = 0;
		virtual void destroy_robot(Ogre::Entity *entity) = 0;
		virtual Robot *get_robot(Ogre::Entity *entity) = 0;
		virtual int get_robot_count() = 0;
	};

}

#endif //CYMO_ROBOT_SERVICE_INTERFACE_H
