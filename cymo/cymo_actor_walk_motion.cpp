//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
//OGRE_END

#include "cymo_actor_walk_motion.h"

#include "cymo_actor.h"

using namespace CYMO;

//ActorWalkMotion

ActorWalkMotion::ActorWalkMotion(Actor *actor, const QString &name, const ActorMoveMotionParams &params, ActorMotion *parent) : ActorMoveMotion(actor, name, params, AMT_WALK, parent)
{
}

ActorWalkMotion::~ActorWalkMotion()
{
}

void ActorWalkMotion::_enable(bool enabled)
{
	for (int i = 0; i < _anims.size(); i++) {
		if (_anims[i]) {
			if (enabled)
				_anims[i]->setTimePosition(_anims[i]->getLength() * 0.25f);
			_anims[i]->setEnabled(enabled);
		}
	}
}

Ogre::Vector3 ActorWalkMotion::_move_direction()
{
	return _actor->get_direction();
}