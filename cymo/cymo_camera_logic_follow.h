//Gilles Cadet (March 2010)

#ifndef CYMO_CAMERA_LOGIC_FOLLOW_H
#define CYMO_CAMERA_LOGIC_FOLLOW_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_camera_logic.h"

//#define DEBUG_DRAW_CYMO_CAMERA_LOGIC_FOLLOW

namespace CYMO
{
	
	class Actor;
	class Navigation;
	struct WorldCursor;

	//CameraLogicFollow
	class CameraLogicFollow : public CameraLogic
	{
		
		Q_OBJECT

	public:
		CameraLogicFollow(const QString &name);
		virtual ~CameraLogicFollow();

	public: //overriden from CameraLogic
		void _attach();
		void _detach();
		void _update(Ogre::Camera &camera, const WorldCursor &cursor, float elpasedTime, float alpha);
	
	private:
		void _update_direction(Ogre::Camera &camera, Actor *actor, float elapsed_time, float alpha, bool is_moving, bool is_walking, Ogre::Vector3 rot_vector);
		void _update_position(Ogre::Camera &camera, Actor *actor, float elapsed_time, float alpha, bool is_moving);
		void _update_tracking_distance();

	private:
		float _normal_tracking_distance;
		const float _min_tracking_distance;
		const float _max_tracking_distance;
		float _tracking_distance;
		float _not_moving_time;
#ifdef DEBUG_DRAW_CYMO_CAMERA_LOGIC_FOLLOW
		Ogre::ManualObject *_camera_object;
		Ogre::Vector3 _hit_points[256];
		int _hit_index;
		int _hit_count;
#endif
	};


}

#endif //CYMO_CAMERA_LOGIC_FOLLOW_H