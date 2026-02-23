//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
#include "OgreManualObject.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_actor_sit_motion.h"

#include "cymo_actor.h"
#include "cymo_actor_service_interface.h"
#include "cymo_ground_service_interface.h"
#include "cymo_system.h"
#include "cymo_world.h"

#include <QtDebug>

using namespace CYMO;

#define CYMO_ACTOR_SIT_SPEED				4.0f
#define CYMO_ACTOR_SIT_APPROACH_SPEED		1.0f
#define CYMO_ACTOR_SIT_ROTATION_SPEED		360
//#define CYMO_ACTOR_SIT_ROTATION_SPEED		60
#define CYMO_ACTOR_SIT_MERGE_DISTANCE		0.01f
#define CYMO_ACTOR_SIT_ANGLE_MERGE			0.01f

//ActorSitMotion

ActorSitMotion::ActorSitMotion(Actor *actor, const QString &name, ActorMotion *parent) : ActorMotion(actor, name, AMT_SIT, parent),
_target_setted(false),
_approach_done(false),
_rotation_done(false)
{
#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
	_sit_object = new Ogre::ManualObject("actor_sit_object");
	World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode()->attachObject(_sit_object);
#endif
}

ActorSitMotion::~ActorSitMotion()
{
#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
	World::instance()->_get_scene_manager()->destroySceneNode(_sit_object->getParentSceneNode());
	delete _sit_object;
#endif
}

#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
void ActorSitMotion::_draw()
{
	_sit_object->clear();
	if (_target_setted) {
		_sit_object->begin("", Ogre::RenderOperation::OT_LINE_LIST);	
		_sit_object->position(_actor->get_position() + Ogre::Vector3::UNIT_Y);
		_sit_object->position(_actor->get_position() + Ogre::Vector3::UNIT_Y + _actor->get_direction());		
		_sit_object->position(_target);
		_sit_object->position(_target + Ogre::Vector3::UNIT_Y * 0.5f);
		_sit_object->position(_target);
		_sit_object->position(_target - _direction * 0.5f);
		_sit_object->end();
	}
}
#endif

bool ActorSitMotion::_on_target_reached(ActorMotion *motion, int state)
{
	_actor->stop();
#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
	_draw();
#endif
	_target_setted = false;
	return true;
}

void ActorSitMotion::_update(float elapsed_time, bool fade_out)
{
	if (fade_out)
		return;
	if (_target_setted) { 
		if (!_approach_done) { //approach
			const Ogre::Vector3 cur_position = _actor->get_position();
			Ogre::Vector3 target_direction = _target - cur_position;
			target_direction.y = 0;
			const float target_distance = target_direction.normalise();
			const float step_distance = elapsed_time * CYMO_ACTOR_SIT_APPROACH_SPEED;
			if (target_distance > step_distance)
				_actor->set_position(cur_position + target_direction * step_distance, false);
			else {				
				_actor->set_position(cur_position + target_direction * target_distance, false);
				_approach_done = true;
			}
		}
		if (!_rotation_done) { //orient
			Ogre::Vector3 cur_direction = _actor->get_direction();
			cur_direction.y = 0;
			cur_direction.normalise();
			Ogre::Vector3 right_direction = cur_direction.crossProduct(Ogre::Vector3::UNIT_Y);
			const float remaining_angle = cur_direction.angleBetween(_direction).valueRadians();			
			const float step_angle = Ogre::Degree(CYMO_ACTOR_SIT_ROTATION_SPEED * elapsed_time).valueRadians();
			if (remaining_angle > step_angle) {			
				const float sign = _direction.dotProduct(right_direction) < 0 ? 1 : -1;
				_actor->yaw(Ogre::Radian(step_angle * sign));
#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
				qDebug() << "[ActorSitMotion::_update] yaw " + qNum(Ogre::Radian(step_angle * sign).valueDegrees()) + "°";
#endif
			}
			else {
				_actor->set_direction(_direction);				
				_rotation_done = true;
#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
				qDebug() << "[ActorSitMotion::_update] rotation done";
#endif
			}
		}
#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
		_draw();
#endif
	}
	_add_time_to_anims(elapsed_time * _actor->animation_speed() * CYMO_ACTOR_SIT_SPEED);
	if (_target_setted && _approach_done && _rotation_done && _has_ended())
		_target_reached();
}

void ActorSitMotion::set_target(const Ogre::Vector3 &target, const Ogre::Vector3 &direction, bool anim_start)
{	
	_target = target;
	_direction = direction;
	_direction.y = 0;
	_direction.normalise();
	_target_setted = true;
	_approach_done = false;
	_rotation_done = false;	
#ifdef DEBUG_DRAW_CYMO_ACTOR_SIT_MOTION
	_draw();
#endif
}

void ActorSitMotion::_enable(bool enabled)
{
	for (int i = 0; i < _anims.size(); i++) {
		if (_anims[i]) {
			if (enabled) {
				_anims[i]->setLoop(false);
				_anims[i]->setTimePosition(0);				
			}
			_anims[i]->setEnabled(enabled);
		}
	}
}