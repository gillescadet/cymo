//Gilles Cadet (August 2009)

#ifndef CYMO_CAMERA_LOGIC_H
#define CYMO_CAMERA_LOGIC_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
//OGRE_END

#include "cymo_precompiler.h"
#include "cymo_input_event_state.h"

#include <QObject>
#include <QMouseEvent>

namespace Ogre
{
	class Camera;
}

namespace CYMO
{

	struct WorldCursor;
	
	//CameraLogic
	class CameraLogic : public QObject
	{

		Q_OBJECT

	public:
		CameraLogic(const QString &name, float position_speed, float rotation_speed);
		virtual ~CameraLogic();

	public:
		virtual void attach();
		virtual void detach();		
		const QString name() const { return _name; }
		void update(Ogre::Camera &camera, const WorldCursor &cursor, float elpased_time);
		void change_camera_mode();		

	protected:
		virtual void _attach() {};
		virtual void _detach() {};
		virtual void _update(Ogre::Camera &camera, const WorldCursor &cursor, float elpased_time, float alpha) = 0;
	
	public:	//overriden from QOBject
		virtual bool event(QEvent *);	

	protected:
		int camera_mode() { return _camera_mode; }
		bool _is_key_down(int key) const { return _event_state.key(key) == BS_DOWN; }
		bool _is_mb_down() const { return _is_mbl_down() || _is_mbm_down() || _is_mbr_down(); }
		bool _is_mbl_down() const { return _event_state.mouse(Qt::LeftButton) == BS_DOWN; }
		bool _is_mbm_down() const { return _event_state.key(Qt::MidButton) == BS_DOWN; }
		bool _is_mbr_down() const { return _event_state.key(Qt::RightButton) == BS_DOWN; }
		void _update_direction(Ogre::Camera &camera, float elapsed_time, float alpha, bool is_moving);
		void _update_fov(Ogre::Camera &camera, float alpha, bool is_moving);
		void _update_mode(Ogre::Camera &camera);

	protected:
		float _position_speed;
		float _rotation_speed;
		float _pos_speed_factor;
		float _rot_speed_factor;
		InputEventState _event_state;
		QPoint _mouse_move_pos;
		QPoint _mouse_move_delta;
		int _wheel_pos;
		int _wheel_delta;
		int _camera_mode;
		bool _is_out;
		float _fov_target;
		float _zoom_fov;
		float _normal_fov;
		float _wide_fov;
		Ogre::Vector3 _rot_speed_vector;

	private:
		const QString _name;
	};

}

#endif //CYMO_CAMERA_LOGIC_H