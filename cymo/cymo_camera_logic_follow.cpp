//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
#include "OgreManualObject.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_camera_logic_follow.h"

#include "cymo_actor.h"
#include "cymo_actor_service_interface.h"
#include "cymo_ground_service_interface.h"
#include "cymo_navigation.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_world.h"
#include "cymo_world_cursor.h"

#include <QtDebug>

#define CYMO_CAMERA_LOGIC_FOLLOW_PITCH_LIMIT_NEG_Y			-0.984f //80°
#define CYMO_CAMERA_LOGIC_FOLLOW_PITCH_LIMIT_POS_Y			0.5f //-30°
#define CYMO_CAMERA_LOGIC_FOLLOW_RADIUS						1.0f
#define CYMO_CAMERA_LOGIC_FOLLOW_MIN_TRACKING_DISTANCE		1.0f
#define CYMO_CAMERA_LOGIC_FOLLOW_MAX_TRACKING_DISTANCE		5.0f
#define CYMO_CAMERA_LOGIC_FOLLOW_NORMAL_TRACKING_DISTANCE	3.0f
#define CYMO_CAMERA_LOGIC_NOT_MOVING_DURATION				0.5f

//#define CYMO_CAMERA_LOGIC_APPROACH_CAMERA_WHEN_MOVING

using namespace CYMO;

CameraLogicFollow::CameraLogicFollow(const QString &name) : CameraLogic(name, 20, 0.2),
_tracking_distance(CYMO_CAMERA_LOGIC_FOLLOW_NORMAL_TRACKING_DISTANCE),
_normal_tracking_distance(CYMO_CAMERA_LOGIC_FOLLOW_NORMAL_TRACKING_DISTANCE),
_min_tracking_distance(CYMO_CAMERA_LOGIC_FOLLOW_MIN_TRACKING_DISTANCE),
_max_tracking_distance(CYMO_CAMERA_LOGIC_FOLLOW_MAX_TRACKING_DISTANCE)
{
#ifdef DEBUG_DRAW_CYMO_CAMERA_LOGIC_FOLLOW
	_camera_object = new Ogre::ManualObject("camera_logic_follow");
	World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode()->attachObject(_camera_object);
	_hit_index = 0;
	_hit_count = 0;
#endif
}

CameraLogicFollow::~CameraLogicFollow()
{
#ifdef DEBUG_DRAW_CYMO_CAMERA_LOGIC_FOLLOW
	World::instance()->_get_scene_manager()->destroySceneNode(_camera_object->getParentSceneNode());
	delete _camera_object;
#endif
}

void CameraLogicFollow::_attach()
{
	_not_moving_time = FLT_MAX;
	_normal_tracking_distance = CYMO_CAMERA_LOGIC_FOLLOW_NORMAL_TRACKING_DISTANCE;
	_tracking_distance = _min_tracking_distance;
	_fov_target = _normal_fov;
}

void CameraLogicFollow::_detach()
{
}

void CameraLogicFollow::_update_tracking_distance()
{
	_normal_tracking_distance -= _wheel_delta * 0.01;	
	_normal_tracking_distance = Ogre::Math::Clamp(_normal_tracking_distance, _min_tracking_distance, _max_tracking_distance);
}

void CameraLogicFollow::_update_position(Ogre::Camera &camera, Actor *actor, float elapsed_time, float alpha, bool is_moving)
{
	Ogre::Vector3 world_position = camera.getRealPosition();
	const Ogre::Vector3 actor_head = actor->get_head_position(false) + 0.2f * Ogre::Vector3::UNIT_Y;	
	float alpha_tracking, new_tracking_distance;
#ifdef CYMO_CAMERA_LOGIC_APPROACH_CAMERA_WHEN_MOVING
	if (is_moving)
		_not_moving_time = 0.0f;
	else if (_not_moving_time < CYMO_CAMERA_LOGIC_NOT_MOVING_DURATION)
		_not_moving_time += elapsed_time;
	if (_not_moving_time >= CYMO_CAMERA_LOGIC_NOT_MOVING_DURATION) 
#endif
	{
		alpha_tracking = alpha;
		new_tracking_distance = _normal_tracking_distance;
		Navigation *eye_navigation = World::instance()->ground_service()->get_navigation_by_point("eye", actor_head);
		if (eye_navigation) {
			float hit_distance_min = 1;			
			Ogre::Vector3 target_position = actor_head - camera.getDirection() * _normal_tracking_distance;
			Ogre::Vector3 target_direction = target_position - world_position;
			//check if we can see the target
			GroundServiceInterface *ground_service = World::instance()->ground_service();
			Ogre::Vector3 actor_direction = actor_head - target_position;
			Ogre::Vector3 actor_right = actor_direction.crossProduct(Ogre::Vector3::UNIT_Y);
			actor_right.normalise();
			const int sampling = 3;
			const float radius = CYMO_CAMERA_LOGIC_FOLLOW_RADIUS, alpha_values[3] = {alpha, 1.0f, alpha};
			//const float radius = 1.0f, alpha_values[9] = {0.1f, 0.2f, 0.4f, 0.8f, 1.0f, 0.8f, 0.4f, 0.2f, 0.1f};
			float delta = (2 * radius) / (sampling - 1);
			int sample_index = -1;
			for (int i = 0; i < sampling; i++) {
				const float hit_distance = eye_navigation->get_hit_point(actor_head, target_position + actor_right * (-radius + i * delta), NULL);
				if (hit_distance > 0 && hit_distance < 1) {
					if (alpha_values[i] > alpha_tracking) {
						alpha_tracking = alpha_values[i];
						hit_distance_min = hit_distance;
						sample_index = i;
					}
				}
			}		
			if (hit_distance_min < 1) { //no direct visibility
#ifdef DEBUG_DRAW_CYMO_CAMERA_LOGIC_FOLLOW
				Ogre::Vector3 o = actor_head, d = target_position + actor_right * (-radius + sample_index * delta);
				_hit_points[_hit_index] = o + (d - o) * hit_distance_min;
				_hit_count = __max(256, _hit_count+1);
				_hit_index = (_hit_index+1) % 256;
#endif
				const float len = (target_position - actor_head).length();
				new_tracking_distance = hit_distance_min * len;
				if (new_tracking_distance < _min_tracking_distance)
					new_tracking_distance = _min_tracking_distance;		
				else if (new_tracking_distance > _tracking_distance)
					alpha_tracking = alpha;
				//qDebug() << "[CameraLogicFollow::_update] NO direct visibility: " + qNum(_tracking_distance);
			}		
		}
	}
#ifdef CYMO_CAMERA_LOGIC_APPROACH_CAMERA_WHEN_MOVING
	else {
		new_tracking_distance = _min_tracking_distance;
		alpha_tracking = 2 * alpha;
	}
#endif
	_tracking_distance = (1-alpha_tracking) * _tracking_distance + alpha_tracking * new_tracking_distance;
	Ogre::Vector3 target_position = actor_head - camera.getDirection() * _tracking_distance;
	Ogre::Vector3 target_direction = target_position - world_position;
#ifdef DEBUG_DRAW_CYMO_CAMERA_LOGIC_FOLLOW
	_camera_object->begin("", Ogre::RenderOperation::OT_LINE_LIST);
	for (int i = 0; i < _hit_count; i++) {
		_camera_object->position(_hit_points[i]);
		_camera_object->position(_hit_points[i] + 0.2f * Ogre::Vector3::UNIT_X);
		_camera_object->position(_hit_points[i]);
		_camera_object->position(_hit_points[i] + 0.2f * Ogre::Vector3::UNIT_Y);
		_camera_object->position(_hit_points[i]);
		_camera_object->position(_hit_points[i] + 0.2f * Ogre::Vector3::UNIT_Z);
	}
	_camera_object->end();
#endif
	camera.setPosition(camera.getPosition() + target_position - world_position);	
}

void CameraLogicFollow::_update_direction(Ogre::Camera &camera, Actor *actor, float elapsed_time, float alpha, bool is_moving, bool is_walking, Ogre::Vector3 rot_vector)
{
#if 1
	if (is_moving && !is_walking && _mouse_move_delta.x() == 0) { //limit rotation while moving
		Ogre::Vector3 cur_direction = camera.getDirection();
		cur_direction.y = 0;
		cur_direction.normalise();
		Ogre::Vector3 actor_direction = actor->get_direction();	
		actor_direction.y = 0;
		actor_direction.normalise();
		Ogre::Vector3 right_direction = cur_direction.crossProduct(Ogre::Vector3::UNIT_Y);
		const float remaining_angle = cur_direction.angleBetween(actor_direction).valueRadians();
		const float sign = actor_direction.dotProduct(right_direction) < 0 ? 1 : -1;
		rot_vector.x += remaining_angle * sign * 4;
	}
#endif
	if (is_moving && _mouse_move_delta.y() == 0) //limit rotation while moving
		//rot_vector.y = -(camera.getDirection().y + 0.3) * 4;
		rot_vector.y = -camera.getDirection().y * 4;
	rot_vector.x -= _mouse_move_delta.x(); 
	rot_vector.y -= _mouse_move_delta.y(); 
	if (rot_vector.x != 0 || rot_vector.y != 0 || _rot_speed_vector.squaredLength() > 0.00001) {
		rot_vector *= _rotation_speed;
		_rot_speed_vector = (1 - alpha) * _rot_speed_vector + alpha * rot_vector;
		const Ogre::Vector3 camera_direction_before = camera.getDirection() * _tracking_distance;		
		camera.yaw(Ogre::Radian(_rot_speed_vector.x * elapsed_time));		
		camera.pitch(Ogre::Radian(_rot_speed_vector.y * elapsed_time));
		Ogre::Vector3 new_direction = camera.getDirection();
		if (new_direction.y > CYMO_CAMERA_LOGIC_FOLLOW_PITCH_LIMIT_POS_Y) {
			_rot_speed_vector.y = 0;
			new_direction.y = CYMO_CAMERA_LOGIC_FOLLOW_PITCH_LIMIT_POS_Y;
			const float len = sqrt((new_direction.x * new_direction.x + new_direction.z * new_direction.z) / (1 - new_direction.y * new_direction.y));
			new_direction.x /= len;
			new_direction.z /= len;
			camera.setDirection(new_direction);
		}
		else if (new_direction.y < CYMO_CAMERA_LOGIC_FOLLOW_PITCH_LIMIT_NEG_Y) {
			_rot_speed_vector.y = 0;
			new_direction.y = CYMO_CAMERA_LOGIC_FOLLOW_PITCH_LIMIT_NEG_Y;
			const float len = sqrt((new_direction.x * new_direction.x + new_direction.z * new_direction.z) / (1 - new_direction.y * new_direction.y));
			new_direction.x /= len;
			new_direction.z /= len;
			camera.setDirection(new_direction);
		}
		const Ogre::Vector3 camera_direction_after = camera.getDirection() * _tracking_distance;
		camera.setPosition(camera.getPosition() + camera_direction_before - camera_direction_after);	
	}		
}

void CameraLogicFollow::_update(Ogre::Camera &camera, const WorldCursor &cursor, float elapsed_time, float alpha)
{	
	Actor *actor = World::instance()->actor_service()->get_main_actor();
	if (!actor)
		return;	
#ifdef DEBUG_DRAW_CYMO_CAMERA_LOGIC_FOLLOW
	_camera_object->clear();
#endif
	if (cursor.mode != WCM_LOOK)
		_mouse_move_delta = QPoint();
	Ogre::Vector3 rot_vector = Ogre::Vector3::ZERO;
	//drive actor
	bool is_moving = false, is_walking = false;
	if (actor->motion_type() & (AMT_SIT | AMT_SIT_IDLE)) {
		if (_is_key_down(Qt::Key_W) || _is_key_down(Qt::Key_Up))
			actor->stand_up();
	}
	else {
		is_walking = true;
		if (_is_key_down(Qt::Key_W) || _is_key_down(Qt::Key_Up)) {
			actor->walk_towards(camera.getDirection());
			if (_is_key_down(Qt::Key_A) || _is_key_down(Qt::Key_Left))
				rot_vector.x += 4;
			else if (_is_key_down(Qt::Key_D) || _is_key_down(Qt::Key_Right))
				rot_vector.x -= 4;
		}
		else if (_is_key_down(Qt::Key_S) || _is_key_down(Qt::Key_Down))
			actor->move_back();
		else if (_is_key_down(Qt::Key_A) || _is_key_down(Qt::Key_Left)) {
			if (cursor.mode == WCM_LOOK)
				actor->move_left();
			else
				rot_vector.x += 4;
		}
		else if (_is_key_down(Qt::Key_D) || _is_key_down(Qt::Key_Right)) {
			if (cursor.mode == WCM_LOOK)
				actor->move_right();	
			else 
				rot_vector.x -= 4;
		}
		else
			is_walking = false;
	}
	is_moving = actor->motion_type() == AMT_WALK;
	//special update tracking distance
	_update_tracking_distance();
	//special update position: smooth synchronisation to a tracking distance of head position		
	_update_position(camera, actor, elapsed_time, 0.1f, is_moving);
	//special update direction: mouse look direction and smooth synchronization to actor direction when walking
	_update_direction(camera, actor, elapsed_time, alpha, is_moving, is_walking, rot_vector);
	//common updates
	camera.setFOVy(Ogre::Radian(Ogre::Degree(_normal_fov)));	
	//_update_fov(camera, alpha, is_moving);
	_update_mode(camera);
}