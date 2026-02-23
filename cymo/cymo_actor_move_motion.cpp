//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAnimationState.h"
#include "OgreManualObject.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_actor_move_motion.h"

#include "cymo_actor.h"
#include "cymo_ground_service_interface.h"
#include "cymo_system.h"
#include "cymo_world.h"

#include <QtDebug>

using namespace CYMO;

//ActorMoveMotion

ActorMoveMotion::ActorMoveMotion(Actor *actor, const QString &name, const ActorMoveMotionParams &params, ActorMotionType type, ActorMotion *parent) : ActorMotion(actor, name, type, parent),
_params(params)
{
#ifdef DEBUG_DRAW_CYMO_ACTOR_MOVE_MOTION
	_path_object = new Ogre::ManualObject("actor_move_motion_path" );
	World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode()->attachObject(_path_object);
#endif
}

ActorMoveMotion::~ActorMoveMotion()
{
#ifdef DEBUG_DRAW_CYMO_ACTOR_MOVE_MOTION
	World::instance()->_get_scene_manager()->destroySceneNode(_path_object->getParentSceneNode());
	delete _path_object;
#endif
}

#ifdef DEBUG_DRAW_CYMO_ACTOR_MOVE_MOTION
void ActorMoveMotion::_draw()
{

	_path_object->clear();
	_path_object->begin("", Ogre::RenderOperation::OT_LINE_LIST);
	for (int i = 0; i < _path_queue.size(); i++) {
		_path_object->position(_path_queue[i].first);
		_path_object->position(_path_queue[i].first + Ogre::Vector3::UNIT_Y);
	}
	_path_object->position(_actor->get_position());
	_path_object->position(_actor->get_position() + Ogre::Vector3::UNIT_Y);
	_path_object->position(_actor->get_position() + Ogre::Vector3::UNIT_Y);
	_path_object->position(_actor->get_position() + Ogre::Vector3::UNIT_Y + _move_direction() * _actor->get_speed());
	_path_object->end();
}
#endif

bool ActorMoveMotion::_on_target_reached(ActorMotion *motion, int state)
{
	_actor->stop();
#ifdef DEBUG_DRAW_CYMO_ACTOR_MOVE_MOTION
	_draw();
#endif
	return true;
}

void ActorMoveMotion::_update(float elapsed_time, bool fade_out)
{
	float speed = _actor->get_speed();
	if (!fade_out && _actor->is_master()) { 
		const float remaining_distance = _remaining_distance();
		bool reduce_to_turn_speed = false;
		if (_params.rotation_speed > 0 && remaining_distance >= _params.min_distance) { //update direction						
			Ogre::Vector3 cur_direction = _move_direction();
			cur_direction.y = 0;
			cur_direction.normalise();
			Ogre::Vector3 right_direction = cur_direction.crossProduct(Ogre::Vector3::UNIT_Y);
			Ogre::Vector3 target_direction = _current_target() - _actor->get_position();
			target_direction.y = 0;
			float remaining_angle = cur_direction.angleBetween(target_direction).valueRadians();
			const float sign = target_direction.dotProduct(right_direction) < 0 ? -1 : 1;
			remaining_angle = fabs(remaining_angle);
			if (remaining_angle > 0.001f) {			
				const float turn_angle = __min(remaining_angle, Ogre::Degree(_params.rotation_speed * elapsed_time).valueRadians());
				_actor->yaw(Ogre::Radian(-turn_angle * sign));
				reduce_to_turn_speed = remaining_angle > 0.707f;
			}				
		}
		//udpate position				
		if (reduce_to_turn_speed) { //decelerate to turn
			if (speed > _params.turn_speed) {
				speed -= elapsed_time * _params.acceleration;				
				if (speed <= _params.turn_speed)
					speed = _params.turn_speed;
				_actor->set_speed(speed);
			}
		}
		else if (speed < _params.max_speed) { //accelerate
			speed += elapsed_time * _params.acceleration;			
			if (speed >= _params.max_speed)
				speed = _params.max_speed;			
			_actor->set_speed(speed);
		}
		const float _step_distance = elapsed_time * speed;
		if (!_actor->set_position(_actor->get_position() + _move_direction() * elapsed_time * speed, true, true)) { //position refused
			_target_reached();
			return;
		}
		if (_is_current_target_reached(_step_distance)) { //change target
			_update_current_target();
			if (_path_queue.isEmpty()) { //stop
				_target_reached();
				return;
			}
		}
#ifdef DEBUG_DRAW_CYMO_ACTOR_MOVE_MOTION
		_draw();
#endif
	}
	_add_time_to_anims(elapsed_time * (speed / (_params.animation_speed * _actor->animation_speed())));
}

Ogre::Vector3 ActorMoveMotion::_current_target()
{
	if (_path_queue.size())
		return _path_queue.head().first;
	return _actor->get_position();
}

Ogre::Vector3 ActorMoveMotion::_last_target()
{
	if (_path_queue.size())
		return _path_queue.last().first;
	return _actor->get_position();
}

float ActorMoveMotion::_remaining_distance()
{	
	if (_path_queue.isEmpty())
		return 0.0f;
	QPair<Ogre::Vector3, float> &next = _path_queue.head();
	Ogre::Vector3 segment = _actor->get_position() - next.first;
	segment.y = 0;
	return  _total_distance - next.second + segment.length();
}

bool ActorMoveMotion::_is_current_target_reached(float step_distance)
{
	Ogre::Vector3 target_position = _current_target();
	Ogre::Vector3 actor_position = _actor->get_position();
	Ogre::Vector3 target_direction = target_position - actor_position;
	target_direction.y = 0;
	const float distance = target_direction.normalise();
	if (distance > _min_distance + 0.05f) //can not be greater
		return true;
	_min_distance = __min(_min_distance, distance);
	if (distance < _params.min_distance) {
		const float d1 = target_direction.dotProduct(actor_position);
		const float d2 = target_direction.dotProduct(target_position);
		return d1 > d2 - step_distance;
	}
	return false;
}

void ActorMoveMotion::_update_current_target()
{
	_min_distance = FLT_MAX;
	if (_path_queue.isEmpty())
		return;
	_total_distance -= _path_queue.head().second;
	_path_queue.dequeue();
}

void ActorMoveMotion::set_path(QVector<Ogre::Vector3> *mid_points, bool anim_start)
{	
	_total_distance = 0.0f;
	_min_distance = FLT_MAX;
	Ogre::Vector3 previous_point = _actor->get_position();
	_path_queue.clear();	
	for (int i = 0; i < mid_points->size(); i++) {
		Ogre::Vector3 point(_world->ground_service()->clamp_to_ground(mid_points->at(i)));
		Ogre::Vector3 segment = point - previous_point;
		segment.y = 0;
		const float distance = segment.length();
		if (distance >= _params.min_distance * 1.5) {
			_path_queue.enqueue(QPair<Ogre::Vector3, float>(point, distance));
			_total_distance += distance;
			previous_point = point;
		}
	}
	if (_total_distance < _params.min_distance) {
		_target_reached();
		return;
	}
	if (anim_start)
		_actor->set_speed(_params.min_speed);
#ifdef DEBUG_DRAW_CYMO_ACTOR_MOVE_MOTION
	_draw();
#endif
}