//Gilles Cadet (April 2010)

#ifndef CYMO_REACTOR_FACTORY_H
#define CYMO_REACTOR_FACTORY_H

#include "cymo_precompiler.h"

#include <QString>

namespace Ogre
{
	class Entity;
}

namespace CYMO
{

	class Reactor;

	//ReactorFactory
	class ReactorFactory
	{
	public:
		ReactorFactory();
		virtual ~ReactorFactory();

	public:
		Reactor *create_reactor(Ogre::Entity *entity, const QString &type);
		void destroy_reactor(Reactor *reactor);
	};

}

#endif //CYMO_REACTOR_FACTORY_H