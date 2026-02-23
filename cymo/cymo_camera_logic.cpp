//Gilles Cadet (August 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_camera_logic.h"

#include <QMouseEvent>
#include <QtDebug>

//#define DEBUG_CYMO_CAMERA_LOGIC

using namespace CYMO;

CameraLogic::CameraLogic(const QString &name, float position_speed, float rotation_speed) :
_name(name),
_position_speed(position_speed), 
_rotation_speed(rotation_speed),
_camera_mode(0),
_wheel_delta(0),
_zoom_fov(20),
_normal_fov(60),
_wide_fov(60),
_rot_speed_vector(Ogre::Vector3::ZERO)
{
	_fov_target = _normal_fov;
}

CameraLogic::~CameraLogic()
{
}


void CameraLogic::attach()
{
	_event_state.clear();
	_attach();
}

void CameraLogic::detach()
{
	_detach();
}

bool CameraLogic::event(QEvent *event)
{
	switch(event->type()) //event bufferisation
	{
	case QEvent::FocusIn:
		break;
	case QEvent::FocusOut:
		_event_state.clear();
		break;
	case QEvent::KeyPress: 
		_event_state.set_key(((QKeyEvent *)event)->key(), BS_DOWN);	
		//if (((QKeyEvent *)event)->key() == Qt::Key_F5)
		//_camera_mode++;
		break;
	case QEvent::KeyRelease: 
		_event_state.set_key(((QKeyEvent *)event)->key(), BS_UP);	
		break;
	case QEvent::MouseButtonPress: 
		{
			QMouseEvent *mev = (QMouseEvent *)event;
			_event_state.set_mouse(mev->button(), BS_DOWN);	
			_mouse_move_pos = mev->pos();
			_mouse_move_delta = QPoint();
#ifdef DEBUG_CYMO_CAMERA_LOGIC
			qDebug() << "[CameraLogic::event] mouve press " + qNum(mev->button()) + ", pos " + qNum(mev->pos().x()) + ", " + qNum(mev->pos().y());
#endif
		}
		break;
	case QEvent::MouseButtonRelease: 
		{
			QMouseEvent *mev = (QMouseEvent *)event;
			_event_state.set_mouse(mev->button(), BS_UP);					
			_mouse_move_pos = mev->pos();
			_mouse_move_delta = QPoint();
#ifdef DEBUG_CYMO_CAMERA_LOGIC
			qDebug() << "[CameraLogic::event] mouve release " + qNum(mev->button()) + ", pos " + qNum(mev->pos().x()) + ", " + qNum(mev->pos().y());
#endif
			break;
		}
	case QEvent::MouseMove:
		{
			QMouseEvent *mev = (QMouseEvent *)event;
			if (mev->buttons()) {
				_mouse_move_delta += mev->pos() - _mouse_move_pos;
				_mouse_move_pos = mev->pos();
#ifdef DEBUG_CYMO_CAMERA_LOGIC
				qDebug() << "[CameraLogic::event] mouve move " + qNum(mev->buttons()) + ", pos " + qNum(mev->pos().x()) + ", " + qNum(mev->pos().y());
#endif
			}
			break;
		}
	case QEvent::Wheel:
		{
			const int delta = ((QWheelEvent *)event)->delta();
			_wheel_pos += ((QWheelEvent *)event)->delta();
			_wheel_delta += delta;
		}
		break;
	default:
		return QObject::event(event);
	}
	return true;
}

void CameraLogic::update(Ogre::Camera &camera, const WorldCursor &cursor, float elapsed_time)
{
	//aplha
	elapsed_time = __min(elapsed_time, 0.05); //min of 20 fps
	float alpha = elapsed_time / 0.1f;
	//speed factor
	_pos_speed_factor = 1.0f;
	_rot_speed_factor = 1.0f;
	if (_is_key_down(Qt::Key_Shift)) {
		_pos_speed_factor *= 5;
		_rot_speed_factor *= 2;
		if (_is_key_down(Qt::Key_Control))
			_pos_speed_factor *= 5;
	}
	//specific update
	_update(camera, cursor, elapsed_time, alpha);
	//clear deltas
	_mouse_move_delta = QPoint();	
	_wheel_delta = 0;
}

void CameraLogic::_update_fov(Ogre::Camera &camera, float alpha, bool is_moving)
{
	//update fov
	const float cur_fov = camera.getFOVy().valueDegrees();
	if (is_moving)
		_fov_target = _normal_fov;
	else {
		_fov_target -= _wheel_delta * 0.1;	
		_fov_target = __min(_fov_target, _wide_fov);
		_fov_target = __max(_fov_target, _zoom_fov);
	}
	float new_fov = (1 - alpha) * cur_fov + alpha * _fov_target;
	camera.setFOVy(Ogre::Radian(Ogre::Degree(new_fov)));	
}

void CameraLogic::_update_mode(Ogre::Camera &camera)
{
	//show type
	Ogre::PolygonMode pm;
	switch (camera_mode() % 3)
	{
	case 0: pm = Ogre::PM_SOLID; break;
	case 1: pm = Ogre::PM_WIREFRAME; break;
	case 2: pm = Ogre::PM_POINTS; break;
	}
	camera.setPolygonMode(pm);
}

void CameraLogic::_update_direction(Ogre::Camera &camera, float elapsed_time, float alpha, bool is_moving)
{
	//update direction
	Ogre::Vector3 rot_vector(Ogre::Vector3::ZERO);
	rot_vector.x = -_mouse_move_delta.x(); 
	if (is_moving && _mouse_move_delta.y() == 0)
		rot_vector.y = -camera.getDirection().y * 4; //limit rotation to yaw while moving
	else
		rot_vector.y = -_mouse_move_delta.y(); 			
	rot_vector *= _rotation_speed * _rot_speed_factor;
	_rot_speed_vector = (1 - alpha) * _rot_speed_vector +  alpha * rot_vector;
	camera.yaw(Ogre::Radian(_rot_speed_vector.x * elapsed_time));
	camera.pitch(Ogre::Radian(_rot_speed_vector.y * elapsed_time));
}

void CameraLogic::change_camera_mode()
{
	_camera_mode++;
}