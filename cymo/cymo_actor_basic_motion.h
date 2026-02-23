//Gilles Cadet (April 2010)

#ifndef CYMO_ACTOR_BASIC_MOTION_H
#define CYMO_ACTOR_BASIC_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"

namespace CYMO
{

	//ActorBasicMotion
	class ActorBasicMotion : public ActorMotion
	{
	protected: //overriden from ActorMotion
		void _update(float elapsed_time, bool fade_out) { _add_time_to_anims(elapsed_time); }

	protected:
		ActorBasicMotion(Actor *actor, const QString &name, ActorMotion *parent) : ActorMotion(actor, name, AMT_CHILD, parent) {}
		virtual ~ActorBasicMotion() {}
	
		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_BASIC_MOTION_H