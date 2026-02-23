//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
//OGRE_BEGIN

#include "cymo_actor_idle_motion.h"

#include "cymo_actor.h"
#include "cymo_actor_motion.h"
#include "cymo_actor_look_motion.h"
#include "cymo_actor_motion_set.h"
#include "cymo_actor_point_out_motion.h"
#include "cymo_actor_service_interface.h"
#include "cymo_world.h"

#define CYMO_ACTOR_IDLE_MOTION_FADE_SPEED	4.0f

using namespace CYMO;

ActorIdleMotion::ActorIdleMotion(Actor *actor, const QString &name, ActorMotionType type, ActorMotion *parent) : ActorMotion(actor, name, type, parent),
_motion_set(new ActorMotionSet("idle_" + actor->name(), CYMO_ACTOR_IDLE_MOTION_FADE_SPEED)),
_idle_base_motion(NULL),
_idle_top_motion(NULL),
_idle_head_motion(NULL),
_look_motion(NULL),
_point_out_motion(NULL)
{
}

ActorIdleMotion::~ActorIdleMotion()
{
	if (_idle_base_motion)
		World::instance()->actor_service()->destroy_motion(_idle_base_motion);
	if (_idle_top_motion)
		World::instance()->actor_service()->destroy_motion(_idle_top_motion);
	if (_idle_head_motion)
		World::instance()->actor_service()->destroy_motion(_idle_head_motion);
	if (_look_motion)
		World::instance()->actor_service()->destroy_motion(_look_motion);
	if (_point_out_motion)
		World::instance()->actor_service()->destroy_motion(_point_out_motion);
	delete _motion_set;
}

void ActorIdleMotion::_update(float elapsed_time, bool fade_out)
{
	_add_time_to_anims(elapsed_time * _actor->animation_speed());
	_motion_set->update(elapsed_time, fade_out);
}

void ActorIdleMotion::_init_state()
{
	_state = AIMS_RELAX;
	_motion_set->set_weight(0.0f);
	_motion_set->enable(_idle_base_motion);
	_motion_set->enable(_idle_top_motion);
	_motion_set->enable(_idle_head_motion);
}

void ActorIdleMotion::_change_state(int new_state)
{
	if (_state == new_state)
		return;
	_state = (ActorIdleMotionState)new_state;
	_motion_set->fade_out_all();
	switch (_state)
	{
	case AIMS_RELAX:
		_motion_set->fade_in(_idle_base_motion);
		_motion_set->fade_in(_idle_top_motion);
		_motion_set->fade_in(_idle_head_motion);
		break;
	case AIMS_LOOK:
		_motion_set->fade_in(_idle_base_motion);
		_motion_set->fade_in(_idle_top_motion);
		_motion_set->fade_in(_look_motion);
		break;
	case AIMS_POINT_OUT:
		_motion_set->fade_in(_idle_base_motion);		
		_motion_set->fade_in(_point_out_motion);
		break;
	}
}

//void ActorIdleMotion::relax()
//{
//	change_state(AIMS_RELAX);
//}
//
//void ActorIdleMotion::track_look()
//{
//	change_state(AIMS_LOOK);
//}
//
//void ActorIdleMotion::track_point_out()
//{
//	change_state(AIMS_POINT_OUT);
//}

void ActorIdleMotion::_set_weight(float weight)
{
	ActorMotion::_set_weight(weight);
	_motion_set->set_weight(weight);
}

void ActorIdleMotion::_enable(bool enabled)
{
	ActorMotion::_enable(enabled);
	if (enabled)
		_init_state();
	else
		_motion_set->disable_all();	
}

void ActorIdleMotion::set_idle_base_motion(const QString &idle_base_motion)
{
	if (_idle_base_motion)
		World::instance()->actor_service()->destroy_motion(_idle_base_motion);
	_idle_base_motion = World::instance()->actor_service()->create_motion(_actor, idle_base_motion, this);
}

void ActorIdleMotion::set_idle_top_motion(const QString &idle_top_motion)
{
	if (_idle_top_motion)
		World::instance()->actor_service()->destroy_motion(_idle_top_motion);
	_idle_top_motion = World::instance()->actor_service()->create_motion(_actor, idle_top_motion, this);
}

void ActorIdleMotion::set_idle_head_motion(const QString &idle_head_motion)
{
	if (_idle_head_motion)
		World::instance()->actor_service()->destroy_motion(_idle_head_motion);
	_idle_head_motion = World::instance()->actor_service()->create_motion(_actor, idle_head_motion, this);
}

void ActorIdleMotion::set_look_motion(const QString &look_motion)
{
	if (_look_motion)
		World::instance()->actor_service()->destroy_motion(_look_motion);
	_look_motion = static_cast<ActorLookMotion *>(World::instance()->actor_service()->create_motion(_actor, look_motion, this));
}

void ActorIdleMotion::set_point_out_motion(const QString &point_out_motion)
{
	if (_point_out_motion)
		World::instance()->actor_service()->destroy_motion(_point_out_motion);
	_point_out_motion = static_cast<ActorPointOutMotion *>(World::instance()->actor_service()->create_motion(_actor, point_out_motion, this));

}