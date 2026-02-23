//Gilles Cadet (April 2010)

#ifndef CYMO_ACTOR_MOTION_SET_H
#define CYMO_ACTOR_MOTION_SET_H

#include <cymo_precompiler.h>

#include <QSet>

namespace CYMO
{

	class ActorMotion;

	//ActorMotionSet
	class ActorMotionSet
	{
	public:
		ActorMotionSet(const QString &name, float fade_speed);
		virtual ~ActorMotionSet();

	public:
		void disable(ActorMotion *motion);
		void disable_all();
		void enable(ActorMotion *motion);
		void fade_in(ActorMotion *motion);
		void fade_out(ActorMotion *motion);
		void fade_out_all();
		float get_weight() const { return _weight; }
		const QString &name() const { return _name; }
		void set_weight(float weight) { _weight = __max(0.0f, __min(1.0f, weight)); }
		void update(float elapsed_time, bool fade_out);		

	private:
		const QString _name;
		const float _fade_speed;
		QSet<ActorMotion *> _active_motions;
		QSet<ActorMotion *> _fade_in_motions;
		QSet<ActorMotion *> _fade_out_motions;
		float _weight;
	};

}

#endif //CYMO_ACTOR_MOTION_SET_H