//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_teleportation_reactor.h"

#include "cymo_actor.h"
#include "cymo_actor_service_interface.h"
#include "cymo_world.h"
#include "cymo_zone.h"
#include "cymo_zone_manager.h"

#define CYMO_CHAIR_REACTOR_TARGET_DISTANCE		0.4f

using namespace CYMO;

//TeleportationReactor

TeleportationReactor::TeleportationReactor(Ogre::Entity *entity, const QString &type) : Reactor(entity, type),
_zone(NULL)
{
}

TeleportationReactor::~TeleportationReactor()
{
}

void TeleportationReactor::_on_action()
{	
	Actor *actor = World::instance()->actor_service()->get_main_actor();
	if (!actor || !zone())
		return;
	Ogre::SceneNode *from_node = entity()->getParentSceneNode();
	if (!World::instance()->_get_scene_manager()->hasEntity(zone()->name().toStdString()))
		return;
	Ogre::SceneNode *to_node = World::instance()->_get_scene_manager()->getEntity(zone()->name().toStdString())->getParentSceneNode();
	World::instance()->show_message("Téléportation demandée : \"" + zone()->description() + "\"", WMT_PLAYER);
	actor->teleport(from_node->_getDerivedPosition(), to_node->_getDerivedPosition());
}

Zone *TeleportationReactor::zone()
{
	if (!_zone)
		_zone = ZoneManager::instance()->get_zone_by_entity(entity());
	return _zone;

}