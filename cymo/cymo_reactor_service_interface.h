//Gilles Cadet (April 2010)

#ifndef CYMO_REACTOR_SERVICE_INTERFACE_H
#define CYMO_REACTOR_SERVICE_INTERFACE_H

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

	class Reactor;

	//ReactorServiceInterface
	class ReactorServiceInterface : public ServiceInterface
	{
	public:
		virtual Reactor *create_reactor(Ogre::Entity *entity, QString type) = 0;
		virtual void destroy_reactor(Ogre::Entity *entity) = 0;
	};

}

#endif //CYMO_REACTOR_SERVICE_INTERFACE_H
