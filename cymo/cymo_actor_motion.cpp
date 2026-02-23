//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
#include "OgreEntity.h"
//OGRE_END

#include "cymo_actor_motion.h"

#include "cymo_actor.h"
#include "cymo_world.h"

#include <QtDebug>

//#define DEBUG_CYMO_ACTOR_MOTION

using namespace CYMO;

//ActorMotion

ActorMotion::ActorMotion(Actor *actor, const QString &name, ActorMotionType type, ActorMotion *parent) :
_actor(actor),
_name(name),
_type(type),
_parent(parent),
_weight(0.0f),
_enabled(true),
_reversed(false)
{
	_world = World::instance();
}

ActorMotion::~ActorMotion()
{
}

Ogre::AnimationState *ActorMotion::add_animation(const QString &animation)
{
	Ogre::AnimationState *anim = _actor->_get_unique_animation_state(animation);
	anim->setLoop(true);
	anim->setWeight(_weight);
	_anims.append(anim);
	return anim;
}

void ActorMotion::_add_time_to_anims(float elapsed_time, int first_anim_index)
{
	if (_reversed)
		elapsed_time = -elapsed_time;
	for (int i = first_anim_index; i < _anims.size(); i++)	
		if (_anims[i])
			_anims[i]->addTime(elapsed_time);
}

bool ActorMotion::_has_ended(int first_anim_index)
{
	for (int i = first_anim_index; i < _anims.size(); i++)	
		if (_anims[i] && !_anims[i]->hasEnded())
			return false;
	return true;
}

void ActorMotion::enable(bool enabled)
{
#ifdef DEBUG_CYMO_ACTOR_MOTION
	qDebug() << "[ActorMotion::enable] type " + qNum(_type) + " enabled " + qNum(enabled)
#endif
	_enabled = enabled;
	if (!_enabled)
		set_weight(0.0f);
	return _enable(enabled);
}

void ActorMotion::update(float elapsed_time, bool fade_out)
{
#if 1 //hack for prototype demo: must be checked
	Q_ASSERT_X(_enabled, "ActorMotion::update", "can not update a disabled motion");
#endif
	_update(elapsed_time, fade_out);
}

void ActorMotion::_enable(bool enabled)
{
	for (int i = 0; i < _anims.size(); i++) {
		if (_anims[i]) {
			//if (enabled)
				//_anims[i]->setTimePosition(0.0f);
			_anims[i]->setEnabled(enabled);
		}
	}
}

void ActorMotion::add_weight(float weight)
{
	weight += _weight;
	if (weight < 0.0f)
		weight = 0.0f;
	if (weight > 1.0f)
		weight = 1.0f;
	set_weight(weight);
}

void ActorMotion::change_state(int new_state)
{
	_change_state(new_state);
}

void ActorMotion::set_weight(float weight)
{
	_set_weight(weight);
}

void ActorMotion::_set_weight(float weight)
{
	if (weight != _weight) {
		_weight = weight;
		for (int i = 0; i < _anims.size(); i++) {
			if (_anims[i])
				_anims[i]->setWeight(_weight);
		}
	}
}

void ActorMotion::add_listener(ActorMotionListener *listener)
{
	_listeners.insert(listener);
}
	
void ActorMotion::remove_listener(ActorMotionListener *listener)
{
	_listeners.remove(listener);
}

void ActorMotion::_target_reached(int state)
{
	//call listeners first
	for (QSet<ActorMotionListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it)
		if ((*it)->_on_target_reached(this, state))
			return;
	//then do default behaviour
	_on_target_reached(this, state);
}

void ActorMotion::reverse(bool reversed)
{
	_reversed = reversed;
}

const QString ActorMotion::unique_name() const
{
	if (_parent)
		return _parent->unique_name() + "_" + _name;
	return _actor->name() + "_" + _name;
}