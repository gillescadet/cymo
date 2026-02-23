//Gilles Cadet (April 2010)

#ifndef CYMO_ACTOR_POINT_OUT_MOTION_H
#define CYMO_ACTOR_POINT_OUT_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"

//#define DEBUG_DRAW_CYMO_ACTOR_POINT_OUT_MOTION

namespace Ogre
{
	class ManualObject;
	class ParticleSystem;
}

namespace CYMO
{

	//ActorPointOutMotion
	class ActorPointOutMotion : public ActorMotion
	{
	public:		
		void add_particle_system(const QString &particle_system_name);
		void set_horizontal_animation(const QString &animation);
		void set_vertical_animation(const QString &animation);		

	protected: //overriden from ActorMotion
		void _enable(bool enabled);
		void _update(float elapsed_time, bool fade_out);

	protected:
		ActorPointOutMotion(Actor *actor, const QString &name, ActorMotion *parent);
		virtual ~ActorPointOutMotion();

	private:
		void _disable_particles();
		void _enable_particles();
	
	private:
#ifdef DEBUG_DRAW_CYMO_ACTOR_POINT_OUT_MOTION
		Ogre::ManualObject *_point_out_object;
#endif
		Ogre::SceneNode *_particle_node;
		QVector<Ogre::ParticleSystem *> _particles;

		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_POINT_OUT_MOTION_H