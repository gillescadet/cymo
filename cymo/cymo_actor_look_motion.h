//Gilles Cadet (April 2010)

#ifndef CYMO_ACTOR_LOOK_MOTION_H
#define CYMO_ACTOR_LOOK_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"

//#define DEBUG_DRAW_CYMO_ACTOR_LOOK_MOTION

namespace Ogre
{
	class ManualObject;
}

namespace CYMO
{

	//ActorLookMotion
	class ActorLookMotion : public ActorMotion
	{
	public:		
		void set_horizontal_animation(const QString &animation);
		void set_vertical_animation(const QString &animation);		

	protected: //overriden from ActorMotion
		void _enable(bool enabled);
		void _update(float elapsed_time, bool fade_out);

	protected:
		ActorLookMotion(Actor *actor, const QString &name, ActorMotion *parent);
		virtual ~ActorLookMotion();
	
	private:
#ifdef DEBUG_DRAW_CYMO_ACTOR_LOOK_MOTION
		Ogre::ManualObject *_look_object;
#endif
		Ogre::Vector2 _last_angles;

		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_LOOK_MOTION_H