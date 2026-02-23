//Gilles Cadet (April 2010)

#include "cymo_reactor_factory.h"

#include "cymo_reactor.h"
#include "cymo_chair_reactor.h"
#include "cymo_teleportation_reactor.h"

using namespace CYMO;

//ReactorFactory

ReactorFactory::ReactorFactory()
{
}

ReactorFactory::~ReactorFactory()
{
}

Reactor *ReactorFactory::create_reactor(Ogre::Entity *entity, const QString &type)
{
	if (type == "chair")
		return new ChairReactor(entity, type);
	if (type == "teleportation")
		return new TeleportationReactor(entity, type);
	return NULL;
}

void ReactorFactory::destroy_reactor(Reactor *reactor)
{
	delete reactor;
}
