//Gilles Cadet (March 2010)

#ifndef CYMO_ACTOR_IDLE_MOTION_H
#define CYMO_ACTOR_IDLE_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"

namespace CYMO
{

	class ActorLookMotion;
	class ActorMotionSet;
	class ActorPointOutMotion;

	//ActorIdleMotionState
	enum ActorIdleMotionState
	{
		AIMS_RELAX,
		AIMS_LOOK,
		AIMS_POINT_OUT
	};

	//ActorIdleMotion
	class ActorIdleMotion : public ActorMotion
	{
	public:			
		void set_idle_base_motion(const QString &idle_base_motion);
		void set_idle_top_motion(const QString &idle_top_motion);
		void set_idle_head_motion(const QString &idle_head_motion);
		void set_look_motion(const QString &look_motion);
		void set_point_out_motion(const QString &point_out_motion);
		//void track_look();		
		//void track_point_out();
		//void relax();

	protected: //overriden from ActorMotion
		void _change_state(int new_state);
		void _enable(bool enabled);		
		void _set_weight(float weight);
		void _update(float elapsed_time, bool fade_out);

	protected:
		ActorIdleMotion(Actor *actor, const QString &name, ActorMotionType type, ActorMotion *parent);
		virtual ~ActorIdleMotion();

	private:		
		void _init_state();

	private:
		ActorMotion *_idle_base_motion;
		ActorMotion *_idle_top_motion;
		ActorMotion *_idle_head_motion;
		ActorLookMotion *_look_motion;
		ActorPointOutMotion *_point_out_motion;
		ActorIdleMotionState _state;
		ActorMotionSet *_motion_set;

		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_IDLE_MOTION_H