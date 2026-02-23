//Gilles Cadet (April 2010)

#ifndef CYMO_ACTOR_SIT_MOTION_H
#define CYMO_ACTOR_SIT_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"

//#define DEBUG_CYMO_ACTOR_SIT_MOTION
//#define DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION

#include <QPair>
#include <QQueue>

namespace Ogre
{
	class ManualObject;
}

namespace CYMO
{

	class ActorWalkMotion;

	//ActorSitMotion
	class ActorSitMotion : public ActorMotion
	{
	public:	
		void set_target(const Ogre::Vector3 &target, const Ogre::Vector3 &direction, bool anim_start);

	protected: //overriden from ActorMotion
		void _enable(bool enabled);
		void _update(float elapsed_time, bool fade_out);

	protected: //overriden from ActorMotionListener
		bool _on_target_reached(ActorMotion *motion, int state);

	protected:
		ActorSitMotion(Actor *actor, const QString &name, ActorMotion *parent);
		virtual ~ActorSitMotion();

	private:
#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
		void _draw();
#endif

	private:		
		bool _target_setted;
		Ogre::Vector3 _target;	
		Ogre::Vector3 _direction;			
		bool _approach_done;
		bool _rotation_done;
#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
		Ogre::ManualObject *_sit_object;		
#endif


		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_SIT_MOTION_H