//Gilles Cadet (April 2010)

#ifndef CYMO_ACTOR_MOVE_BACK_MOTION_H
#define CYMO_ACTOR_MOVE_BACK_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"
#include "cymo_actor_move_motion.h"

namespace CYMO
{

	//ActorMoveBackMotion
	class ActorMoveBackMotion : public ActorMoveMotion
	{
	protected:
		ActorMoveBackMotion(Actor *actor, const QString &name, const ActorMoveMotionParams &params, ActorMotion *parent);
		virtual ~ActorMoveBackMotion();

	protected: //overriden from ActorMoveMotion
		void _enable(bool enabled);

	protected: //overriden from ActorMoveMotion
		Ogre::Vector3 _move_direction();

		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_MOVE_BACK_MOTION_H