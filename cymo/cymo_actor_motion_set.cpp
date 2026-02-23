//Gilles Cadet (April 2010)

#include "cymo_actor_motion_set.h"

#include "cymo_actor_motion.h"

#include <QtDebug>
#include <QVector>

using namespace CYMO;

//#define DEBUG_CYMO_ACTOR_MOTION_SET

//ActorMotionSet

ActorMotionSet::ActorMotionSet(const QString &name, float fade_speed) :
_name(name),
_fade_speed(fade_speed),
_weight(1.0f)
{
}

ActorMotionSet::~ActorMotionSet()
{
}

void ActorMotionSet::update(float elapsed_time, bool fade_out)
{
	//take a snapshot of all motions to allow motion subcalls to modify current sets and to garbage all done motions without corrupt QSet iterator
	QVector<ActorMotion *> fim, fom, am;
	for (QSet<ActorMotion *>::iterator it = _fade_in_motions.begin(); it != _fade_in_motions.end(); ++it)
		fim.append(*it);
	for (QSet<ActorMotion *>::iterator it = _fade_out_motions.begin(); it != _fade_out_motions.end(); ++it)
		fom.append(*it);
	for (QSet<ActorMotion *>::iterator it = _active_motions.begin(); it != _active_motions.end(); ++it)
		am.append(*it);
	//fade in
	for (int i = 0; i < fim.size(); i++) {
		ActorMotion *motion = fim[i];
		motion->add_weight(elapsed_time * _fade_speed * _weight);			
		if (motion->get_weight() >= _weight) { //fade in finished
			_fade_in_motions.remove(motion); 
			_active_motions.insert(motion); //switch motion to active set
		}
		motion->update(elapsed_time, fade_out);
	}
	//fade out
	for (int i = 0; i < fom.size(); i++) {
		ActorMotion *motion = fom[i];
		motion->add_weight(-elapsed_time * _fade_speed * _weight);			
		if (motion->get_weight() <= 0.0f) { //fade out finished
			_fade_out_motions.remove(motion); 
			motion->enable(false); //disable motion
		}
#if 1
		else
			motion->update(elapsed_time, true);
#endif
	}
	//active motions
	for (int i = 0; i < am.size(); i++) {
		ActorMotion *motion = am[i];
		motion->set_weight(_weight);
		motion->update(elapsed_time, fade_out);
	}
}

void ActorMotionSet::disable(ActorMotion *motion)
{
	if (!motion)
		return;
	_fade_in_motions.remove(motion);
	_active_motions.remove(motion);
	_fade_out_motions.remove(motion);	
	motion->enable(false);
	motion->set_weight(0.0f);
#ifdef DEBUG_CYMO_ACTOR_MOTION_SET
	qDebug() << "[ActorMotionSet::disable] " + name() + " type " + qNum(motion->type());
#endif
}

void ActorMotionSet::fade_in(ActorMotion *motion)
{
	if (!motion)
		return;
	_fade_in_motions.insert(motion);		
	_active_motions.remove(motion);
	_fade_out_motions.remove(motion);		
	motion->enable(true);
#ifdef DEBUG_CYMO_ACTOR_MOTION_SET
	qDebug() << "[ActorMotionSet::_fade_in] " + name() + " type " + qNum(motion->type());
#endif
}

void ActorMotionSet::enable(ActorMotion *motion)
{
	if (!motion)
		return;	
	_fade_in_motions.remove(motion);
	_active_motions.insert(motion);
	_fade_out_motions.remove(motion);	
	motion->set_weight(0.0f);
	motion->enable(true);	
#ifdef DEBUG_CYMO_ACTOR_MOTION_SET
	qDebug() << "[ActorMotionSet::enable] " + name() + " type " + qNum(motion->type());
#endif
}

void ActorMotionSet::fade_out(ActorMotion *motion)
{
	if (!motion)
		return;
	_fade_in_motions.remove(motion);	
	_active_motions.remove(motion);
	_fade_out_motions.insert(motion);		
#ifdef DEBUG_CYMO_ACTOR_MOTION_SET
	qDebug() << "[ActorMotionSet::_fade_out] " + name() + " type " + qNum(motion->type());
#endif
}

void ActorMotionSet::fade_out_all() 
{
	QVector<ActorMotion *> to_fade_out;
	for (QSet<ActorMotion *>::iterator it = _fade_in_motions.begin(); it != _fade_in_motions.end(); ++it)
		to_fade_out.append(*it);
	for (QSet<ActorMotion *>::iterator it = _active_motions.begin(); it != _active_motions.end(); ++it)
		to_fade_out.append(*it);
#ifdef DEBUG_CYMO_ACTOR_MOTION_SET
	qDebug() << "[ActorMotionSet::fade_out_all] " + name();
#endif
	for (int i = 0; i < to_fade_out.size(); i++)
		fade_out(to_fade_out[i]);
}

void ActorMotionSet::disable_all()
{
	QVector<ActorMotion *> to_disable;
		for (QSet<ActorMotion *>::iterator it = _fade_in_motions.begin(); it != _fade_in_motions.end(); ++it)
		to_disable.append(*it);
	for (QSet<ActorMotion *>::iterator it = _active_motions.begin(); it != _active_motions.end(); ++it)
		to_disable.append(*it);
	for (QSet<ActorMotion *>::iterator it = _fade_out_motions.begin(); it != _fade_out_motions.end(); ++it)
		to_disable.append(*it);
#ifdef DEBUG_CYMO_ACTOR_MOTION_SET
	qDebug() << "[ActorMotionSet::disable_all] " + name();
#endif
	for (int i = 0; i < to_disable.size(); i++)
		disable(to_disable[i]);
}
