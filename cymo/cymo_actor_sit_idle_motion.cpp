//Gilles Cadet (April 2010)

#include "cymo_actor_sit_idle_motion.h"

#include "cymo_actor.h"
#include "cymo_actor_look_motion.h"
#include "cymo_actor_service_interface.h"
#include "cymo_world.h"

using namespace CYMO;

ActorSitIdleMotion::ActorSitIdleMotion(Actor *actor) : ActorMotion(actor, AMT_SIT_IDLE)
{
	_look_motion = static_cast<ActorLookMotion *>(World::instance()->actor_service()->create_motion(actor, "empty/look"));
}

ActorSitIdleMotion::~ActorSitIdleMotion()
{
	World::instance()->actor_service()->destroy_motion(_look_motion);
}

void ActorSitIdleMotion::_update(float elapsed_time)
{
	_add_time_to_anims(elapsed_time * _actor->animation_speed());
	if (_look_motion)
		_look_motion->update(elapsed_time);
}

void ActorSitIdleMotion::set_horizontal_animation(const QString &animation)
{
	if (_look_motion)
		_look_motion->set_horizontal_animation(animation);
}

void ActorSitIdleMotion::set_vertical_animation(const QString &animation)
{
	if (_look_motion)
		_look_motion->set_vertical_animation(animation);
}

void ActorSitIdleMotion::set_target(const Ogre::Vector3 &target, bool anim_start)
{
	if (_look_motion)
		_look_motion->set_target(target, anim_start);
}

void ActorSitIdleMotion::_enable(bool enabled)
{
	ActorMotion::_enable(enabled);
	if (_look_motion)
		_look_motion->enable(enabled);
}

