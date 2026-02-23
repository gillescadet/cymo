//Gilles Cadet (March 2010)

#ifndef CYMO_ACTOR_WALK_MOTION_H
#define CYMO_ACTOR_WALK_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"
#include "cymo_actor_move_motion.h"

namespace CYMO
{

	//ActorWalkMotion
	class ActorWalkMotion : public ActorMoveMotion
	{
	protected: //overriden from ActorMotion
		void _enable(bool enabled);

	protected: //overriden from ActorMoveMotion
		Ogre::Vector3 _move_direction();

	protected:
		ActorWalkMotion(Actor *actor, const QString &name, const ActorMoveMotionParams &params, ActorMotion *parent);
		virtual ~ActorWalkMotion();

		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_WALK_MOTION_H