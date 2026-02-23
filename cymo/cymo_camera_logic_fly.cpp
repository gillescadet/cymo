//Gilles Cadet (August 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
//OGRE_END

#include "cymo_actor.h"
#include "cymo_actor_service_interface.h"
#include "cymo_camera_logic_fly.h"
#include "cymo_world.h"
#include "cymo_world_cursor.h"

#include <QtDebug>

using namespace CYMO;

CameraLogicFly::CameraLogicFly(const QString &name) : CameraLogic(name, 2, 0.2),
_position_speed_vector(Ogre::Vector3::ZERO),
_flight(NULL)
{
}

CameraLogicFly::~CameraLogicFly()
{
}

void CameraLogicFly::_attach()
{
}

void CameraLogicFly::_detach()
{
}

void CameraLogicFly::_update(Ogre::Camera &camera, const WorldCursor &cursor, float elapsed_time, float alpha)
{	
	//update position
	Ogre::Vector3 move_vector(Ogre::Vector3::ZERO);
	float flight_speed_factor = 1.0f;
	if (_flight) {
		move_vector = _flight->get_position(_flight_point_index) - camera.getRealPosition();
		const float cur_distance = move_vector.normalise();
		if (cur_distance + 0.01f < _flight_min_distance) //decreasing distance
			_flight_min_distance = cur_distance;
		else { //change target
			_flight_point_index = (_flight_point_index + 1) % _flight->get_point_count();		
			_flight_min_distance = FLT_MAX;
		}
		flight_speed_factor = 5.0f;
	}
	else {
		if (_is_key_down(Qt::Key_W) || _is_key_down(Qt::Key_Up)) 
			move_vector += camera.getDirection();
		if (_is_key_down(Qt::Key_S) || _is_key_down(Qt::Key_Down)) 
			move_vector -= camera.getDirection();
		if (_is_key_down(Qt::Key_A) || _is_key_down(Qt::Key_Left)) 
			move_vector -=	camera.getRight();
		if (_is_key_down(Qt::Key_D) || _is_key_down(Qt::Key_Right)) 
			move_vector += camera.getRight();
		if (_is_key_down(Qt::Key_PageUp)) 
			move_vector += camera.getUp();
		if (_is_key_down(Qt::Key_PageDown)) 
			move_vector -= camera.getUp();
	}
	move_vector *= _position_speed * _pos_speed_factor * flight_speed_factor;
	_position_speed_vector = (1 - alpha) * _position_speed_vector + alpha * move_vector;
	camera.setPosition(camera.getPosition() + _position_speed_vector * elapsed_time);
	//common updates
	if (_flight) {
		const int flight_point_index_prev = (_flight_point_index + _flight->get_point_count() - 1) % _flight->get_point_count();		
		const Ogre::Vector3 prev_pos = _flight->get_position(flight_point_index_prev);
		const Ogre::Vector3 next_pos = _flight->get_position(_flight_point_index);
		const float dmax = (next_pos - prev_pos).length();
		if (dmax > 0.001f) {
			const float dcur = (camera.getRealPosition() - prev_pos).length();		
			const float alpha = __min(dcur, dmax) / dmax;
			const Ogre::Quaternion prev_orientation = _flight->get_orientation(flight_point_index_prev);
			const Ogre::Quaternion next_orientation = _flight->get_orientation(_flight_point_index);
			const Ogre::Quaternion cur_orientation = camera.getOrientation();
			camera.setOrientation(Ogre::Quaternion::nlerp(0.2f, cur_orientation, Ogre::Quaternion::nlerp(alpha, prev_orientation, next_orientation)));
		}
		else {
			camera.setOrientation(_flight->get_orientation(_flight_point_index));
		}
	}
	if (cursor.mode == WCM_LOOK)
		_update_direction(camera, elapsed_time, alpha, false);
	_update_fov(camera, alpha, false);
	_update_mode(camera);
}

void CameraLogicFly::set_flight(Flight *flight)
{
	if (flight && flight->get_point_count())
		_flight = flight;
	else
		_flight = NULL;
	_flight_point_index = 0;
	_flight_min_distance = FLT_MAX;
}