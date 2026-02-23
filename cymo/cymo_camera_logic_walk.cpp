//Gilles Cadet (August 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_camera_logic_walk.h"

#include "cymo_actor.h"
#include "cymo_actor_service_interface.h"
#include "cymo_ground_service_interface.h"
#include "cymo_world.h"
#include "cymo_world_cursor.h"

#include <QtDebug>

using namespace CYMO;

CameraLogicWalk::CameraLogicWalk(const QString &name) : CameraLogic(name, 2, 0.2),
_position_speed_vector(Ogre::Vector3::ZERO)
{
}

CameraLogicWalk::~CameraLogicWalk()
{
}

void CameraLogicWalk::_attach()
{
}

void CameraLogicWalk::_detach()
{
}

void CameraLogicWalk::_update(Ogre::Camera &camera, const WorldCursor &cursor, float elapsed_time, float alpha)
{
	//update position
	Ogre::Vector3 forward = camera.getDirection();
	forward.y = 0;
	forward.normalise();	
	Ogre::Vector3 right = forward.crossProduct(Ogre::Vector3::UNIT_Y);
	Ogre::Vector3 move_vector(Ogre::Vector3::ZERO);
	bool is_moving = false;
	if (_is_key_down(Qt::Key_W) || _is_key_down(Qt::Key_Up)) {
		move_vector += forward;
		is_moving = true;
	}
	if (_is_key_down(Qt::Key_S) || _is_key_down(Qt::Key_Down)) {
		move_vector -= forward;
		is_moving = true;
	}
	if (_is_key_down(Qt::Key_A) || _is_key_down(Qt::Key_Left)) {
		move_vector -=right;
		is_moving = true;
	}
	if (_is_key_down(Qt::Key_D) || _is_key_down(Qt::Key_Right)) {
		move_vector += right;
		is_moving = true;
	}
	Ogre::SceneNode *camera_node = camera.getParentSceneNode();
	Ogre::Vector3 world_position = camera_node->convertLocalToWorldPosition(camera.getPosition());
	move_vector.y += World::instance()->ground_service()->clamp_to_ground(world_position).y + 1.6f - world_position.y;
	move_vector *= _position_speed * _pos_speed_factor;
	_position_speed_vector = (1 - alpha) * _position_speed_vector + alpha * move_vector;
	camera.setPosition(camera.getPosition() + _position_speed_vector * elapsed_time);
	//common updates
	if (cursor.mode == WCM_LOOK)
		_update_direction(camera, elapsed_time, alpha, is_moving);
	_update_fov(camera, alpha, is_moving);
	_update_mode(camera);
}