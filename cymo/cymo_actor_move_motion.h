//Gilles Cadet (April 2010)

#ifndef CYMO_ACTOR_MOVE_MOTION_H
#define CYMO_ACTOR_MOVE_MOTION_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion.h"

//#define DEBUG_DRAW_CYMO_ACTOR_MOVE_MOTION

#include <QPair>
#include <QQueue>

namespace Ogre
{
	class ManualObject;
}

namespace CYMO
{
	//ActorMoveMotionParams
	struct ActorMoveMotionParams
	{
	public:
		float min_distance;
		float min_speed;
		float max_speed;
		float turn_speed;
		float acceleration;
		float rotation_speed;
		float animation_speed;
	};

	//ActorMoveMotion
	class ActorMoveMotion : public ActorMotion
	{
	public:	
		const ActorMoveMotionParams &params() const { return _params; }
		void set_path(QVector<Ogre::Vector3> *mid_points, bool anim_start);

	protected: //overriden from ActorMotion
		void _update(float elapsed_time, bool fade_out);

	protected: //overriden from ActorMotionListener
		bool _on_target_reached(ActorMotion *motion, int state);

	protected:
		ActorMoveMotion(Actor *actor, const QString &name, const ActorMoveMotionParams &params, ActorMotionType type, ActorMotion *parent);
		virtual ~ActorMoveMotion();

	protected:
		virtual Ogre::Vector3 _move_direction() = 0;

	private:
		Ogre::Vector3 _current_target();
#ifdef DEBUG_DRAW_CYMO_ACTOR_MOVE_MOTION
		void _draw();
#endif
		bool _is_current_target_reached(float step_distance);
		Ogre::Vector3 _last_target();		
		float _remaining_distance();		
		void _update_current_target();

	private:
		QQueue<QPair<Ogre::Vector3, float> > _path_queue;	
		float _total_distance;
#ifdef DEBUG_DRAW_CYMO_ACTOR_MOVE_MOTION
		Ogre::ManualObject *_path_object;
#endif
		ActorMoveMotionParams _params;
		float _min_distance;

		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_MOVE_MOTION_H