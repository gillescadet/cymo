//Gilles Cadet (April 2010)

#ifndef CYMO_ACTOR_MOVE_SIDE_MOTION_H
#define CYMO_ACTOR_MOVE_SIDE_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"
#include "cymo_actor_move_motion.h"

namespace CYMO
{

	//ActorMoveSideMotion
	class ActorMoveSideMotion : public ActorMoveMotion
	{
	protected:
		ActorMoveSideMotion(Actor *actor, const QString &name, const ActorMoveMotionParams &params, ActorMotionType type, ActorMotion *parent);
		virtual ~ActorMoveSideMotion();

	protected: //overriden from ActorMoveMotion
		void _enable(bool enabled);

	protected: //overriden from ActorMoveMotion
		Ogre::Vector3 _move_direction();

		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_MOVE_SIDE_MOTION_H