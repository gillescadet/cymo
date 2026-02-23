//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_chair_reactor.h"

#include "cymo_actor.h"
#include "cymo_actor_service_interface.h"
#include "cymo_world.h"

#include <QtDebug>

#define CYMO_CHAIR_REACTOR_TARGET_DISTANCE		0.4f

using namespace CYMO;

//ChairReactor

ChairReactor::ChairReactor(Ogre::Entity *entity, const QString &type) : Reactor(entity, type)
{
}

ChairReactor::~ChairReactor()
{
}

void ChairReactor::_on_action()
{	
	qDebug() << "[ChairReactor::_on_action] sit on " + QString::fromStdString(entity()->getName());
	Actor *actor = World::instance()->actor_service()->get_main_actor();
	if (!actor)
		return;
	Ogre::SceneNode *node = entity()->getParentSceneNode();
	const Ogre::Vector3 dir = node->_getDerivedOrientation().zAxis();
	const Ogre::Vector3 base = node->_getDerivedPosition();
	const Ogre::Vector3 target = base + dir * CYMO_CHAIR_REACTOR_TARGET_DISTANCE;		
	actor->sit(target, dir);		
}