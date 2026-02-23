//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
//OGRE_END

#include "cymo_actor_move_back_motion.h"

#include "cymo_actor.h"

using namespace CYMO;

//ActorMoveBackMotion

ActorMoveBackMotion::ActorMoveBackMotion(Actor *actor, const QString &name, const ActorMoveMotionParams &params, ActorMotion *parent) : ActorMoveMotion(actor, name, params, AMT_MOVE_BACK, parent)
{
}

ActorMoveBackMotion::~ActorMoveBackMotion()
{
}

Ogre::Vector3 ActorMoveBackMotion::_move_direction()
{
	return -_actor->get_direction();
}

void ActorMoveBackMotion::_enable(bool enabled)
{
	for (int i = 0; i < _anims.size(); i++) {
		if (_anims[i]) {
			if (enabled)
				_anims[i]->setTimePosition(0);
			_anims[i]->setEnabled(enabled);
		}
	}
}