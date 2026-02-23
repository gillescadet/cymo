//Gilles Cadet (April 2010)

#ifndef CYMO_ACTOR_SIT_IDLE_MOTION_H
#define CYMO_ACTOR_SIT_IDLE_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"

namespace CYMO
{

	class ActorLookMotion;

	//ActorSitIdleMotion
	class ActorSitIdleMotion : public ActorMotion
	{
	public:		
		void set_horizontal_animation(const QString &animation);
		void set_vertical_animation(const QString &animation);
		void set_target(const Ogre::Vector3 &target, bool anim_start);

	protected: //overriden from ActorMotion
		void _enable(bool enabled);		
		void _update(float elapsed_time);

	protected:
		ActorSitIdleMotion(Actor *actor);
		virtual ~ActorSitIdleMotion();

	private:
		ActorLookMotion *_look_motion;

		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_SIT_IDLE_MOTION_H