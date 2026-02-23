//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
//OGRE_END

#ifndef CYMO_ACTOR_MOTION_STATE_H
#define CYMO_ACTOR_MOTION_STATE_H

#include "cymo_precompiler.h"

#include "cymo_actor_motion_type.h"

#include <QSet>
#include <QVector>

namespace Ogre
{
	class AnimationState;
}

namespace CYMO
{	

	class Actor;
	class ActorMotion;
	class World;

	//ActorMotionListener
	class ActorMotionListener
	{
	protected:
		virtual bool _on_target_reached(ActorMotion *motion, int state) { return false; }

		friend class ActorMotion;
	};

	//ActorMotion
	class ActorMotion : public ActorMotionListener
	{
	public:
		Ogre::AnimationState *add_animation(const QString &animation);		
		void add_weight(float weight);
		void change_state(int new_state);
		void enable(bool enabled);				
		float get_weight() const { return _weight; }		
		const QString unique_name() const;
		const QString motion_name() const { return _name; }		
		void set_weight(float weight);
		ActorMotionType type() const { return _type; }		
		void update(float elapsed_time, bool fade_out);
		void add_listener(ActorMotionListener *listener);
		void remove_listener(ActorMotionListener *listener);	
		void reverse(bool reversed);
		bool reversed() const { return _reversed; }

	protected:				
		virtual void _change_state(int new_state) {}
		virtual void _enable(bool enabled);				
		virtual void _set_weight(float weight);
		virtual void _update(float elapsed_time, bool fade_out) = 0;

	protected:
		ActorMotion(Actor *actor, const QString &name, ActorMotionType type, ActorMotion *parent);
		virtual ~ActorMotion();

	protected:
		void _add_time_to_anims(float elapsed_time, int first_anim_index = 0);		
		bool _has_ended(int first_anim_index = 0);				
		void _target_reached(int state = 0);

	protected:
		const QString _name;
		Actor *_actor;
		ActorMotion *_parent;
		QVector<Ogre::AnimationState *> _anims;		
		World *_world;
		float _weight;
		bool _enabled;
		bool _reversed;
		QSet<ActorMotionListener *> _listeners;

	private:		
		ActorMotionType _type;		

		friend class Actor;
		friend class ActorFactory;
	};

}

#endif //CYMO_ACTOR_MOTION_STATE_H