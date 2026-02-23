//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_camera_logic_head.h"

#include "cymo_actor.h"
#include "cymo_actor_service_interface.h"
#include "cymo_ground_service_interface.h"
#include "cymo_math3d.h"
#include "cymo_world.h"
#include "cymo_world_cursor.h"

#include <QtDebug>

#define CYMO_CAMERA_LOGIC_HEAD_PITCH_LIMIT_NEG_Y	-0.984f //80°
#define CYMO_CAMERA_LOGIC_HEAD_PITCH_LIMIT_POS_Y	0.984f //80°
#define CYMO_CAMERA_LOGIC_HEAD_YAW_LIMIT_NEG_Y		-0.984f //80°
#define CYMO_CAMERA_LOGIC_HEAD_YAW_LIMIT_POS_Y		0.984f //80°


using namespace CYMO;

CameraLogicHead::CameraLogicHead(const QString &name) : CameraLogic(name, 20, 0.2),
_direct_synchronisation(false)
{
}

CameraLogicHead::~CameraLogicHead()
{
}

void CameraLogicHead::_attach()
{
	_fov_target = _normal_fov;
	_direct_synchronisation = true;
}

void CameraLogicHead::_detach()
{
}

void CameraLogicHead::_update_direction(Ogre::Camera &camera, Actor *actor, float elapsed_time, float alpha, bool is_moving, bool is_walking, Ogre::Vector3 rot_vector)
{
	_direct_synchronisation |= actor->motion_type() & AMT_SIT; //very quick action, so be direct
	if (_direct_synchronisation) { //direction synchronisation camera yaw with actor yaw
		camera.setDirection(actor->get_direction());
		_direct_synchronisation = false;
	}
	else { //smooth synchronisation camera yaw with actor yaw
#if 1
		Ogre::Vector3 cur_direction = camera.getDirection();
		cur_direction.y = 0;
		cur_direction.normalise();
		Ogre::Vector3 actor_direction = actor->get_direction();	
		actor_direction.y = 0;
		actor_direction.normalise();
		Ogre::Vector3 right_direction = cur_direction.crossProduct(Ogre::Vector3::UNIT_Y);
		float remaining_angle = cur_direction.angleBetween(actor_direction).valueRadians();
		const float sign = actor_direction.dotProduct(right_direction) < 0 ? 1 : -1;
		if (actor->motion_type() == AMT_SIT_IDLE) { //180° of freedom when sit idle
			remaining_angle -= 0.5f;
			if (remaining_angle < 0)
				remaining_angle = 0;
		}
		rot_vector.x += remaining_angle * sign * 4;
#else
		camera.setOrientation(Ogre::Quaternion::Slerp(0.5f, camera.getOrientation(), actor->get_orientation()));
#endif
	}
	if (is_moving && _mouse_move_delta.y() == 0) //limit pitch while moving
		rot_vector.y = -camera.getDirection().y * 4;
	rot_vector.x -= _mouse_move_delta.x(); 
	rot_vector.y -= _mouse_move_delta.y(); 
	if (rot_vector.x != 0 || rot_vector.y != 0 || _rot_speed_vector.squaredLength() > 0.00001) {
		rot_vector *= _rotation_speed;
		_rot_speed_vector = (1 - alpha) * _rot_speed_vector + alpha * rot_vector;
		camera.yaw(Ogre::Radian(_rot_speed_vector.x * elapsed_time));		
		camera.pitch(Ogre::Radian(_rot_speed_vector.y * elapsed_time));
		Ogre::Vector3 new_direction = camera.getDirection();
		if (new_direction.y > CYMO_CAMERA_LOGIC_HEAD_PITCH_LIMIT_POS_Y) {
			_rot_speed_vector.y = 0;
			new_direction.y = CYMO_CAMERA_LOGIC_HEAD_PITCH_LIMIT_POS_Y;
			const float len = sqrt((new_direction.x * new_direction.x + new_direction.z * new_direction.z) / (1 - new_direction.y * new_direction.y));
			new_direction.x /= len;
			new_direction.z /= len;
			camera.setDirection(new_direction);
		}
		else if (new_direction.y < CYMO_CAMERA_LOGIC_HEAD_PITCH_LIMIT_NEG_Y) {
			_rot_speed_vector.y = 0;
			new_direction.y = CYMO_CAMERA_LOGIC_HEAD_PITCH_LIMIT_NEG_Y;
			const float len = sqrt((new_direction.x * new_direction.x + new_direction.z * new_direction.z) / (1 - new_direction.y * new_direction.y));
			new_direction.x /= len;
			new_direction.z /= len;
			camera.setDirection(new_direction);
		}
		//synchronise actor with camera direction
		if (actor->motion_type() & AMT_IDLE || is_walking)
			actor->set_direction(camera.getDirection());
	}		
}


void CameraLogicHead::_update(Ogre::Camera &camera, const WorldCursor &cursor, float elapsed_time, float alpha)
{	
	Actor *actor = World::instance()->actor_service()->get_main_actor();
	if (!actor)
		return;
	if (cursor.mode != WCM_LOOK)
		_mouse_move_delta = QPoint();
	//update position
	Ogre::Vector3 rot_vector = Ogre::Vector3::ZERO;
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
	//special update position: direct synchronisation with to head position
	Ogre::Vector3 world_position = camera.getRealPosition();
	const Ogre::Vector3 actor_head = actor->get_head_position(true) + 0.15f * camera.getDirection();
	//const Ogre::Vector3 actor_head = actor->get_head_position(true)  - 3 * camera.getDirection();
	camera.setPosition(camera.getPosition() + actor_head - world_position);		
	//special update direction: mouse look direction and smooth synchronization to actor direction when walking	
	_update_direction(camera, actor, elapsed_time, alpha, is_moving, is_walking, rot_vector);
#if 0
	if (actor->is_idle() && !cursor.hit_point.is_empty())
		actor->look(cursor.hit_point.position);
#endif
#if 0
	camera.setDirection(actor->get_look_direction());
	Ogre::Vector2 rot_vector(Ogre::Vector2::ZERO);
	rot_vector.x -= _mouse_move_delta.x(); 
	rot_vector.y += _mouse_move_delta.y(); 
	if (rot_vector != Ogre::Vector2::ZERO)
		actor->look_towards(actor->get_look_angles() + rot_vector * elapsed_time);
#endif
	//common updates	
	_update_fov(camera, alpha, is_moving);
	_update_mode(camera);
}