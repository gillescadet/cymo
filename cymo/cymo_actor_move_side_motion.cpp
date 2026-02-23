//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
//OGRE_END

#include "cymo_actor_move_side_motion.h"

#include "cymo_actor.h"

using namespace CYMO;

//ActorMoveSideMotion

ActorMoveSideMotion::ActorMoveSideMotion(Actor *actor, const QString &name, const ActorMoveMotionParams &params, ActorMotionType type, ActorMotion *parent) : ActorMoveMotion(actor, name, params, type, parent)
{
}

ActorMoveSideMotion::~ActorMoveSideMotion()
{
}

Ogre::Vector3 ActorMoveSideMotion::_move_direction()
{
	Ogre::Vector3 right = _actor->get_direction().crossProduct(Ogre::Vector3::UNIT_Y);
	return _reversed ? -right : right;
}

void ActorMoveSideMotion::_enable(bool enabled)
{
	for (int i = 0; i < _anims.size(); i++) {
		if (_anims[i]) {
			if (enabled)
				_anims[i]->setTimePosition(0);
			_anims[i]->setEnabled(enabled);
		}
	}
}