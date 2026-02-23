//Gilles Cadet (March 2010)

#ifndef CYMO_ROBOT_H
#define CYMO_ROBOT_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
#include "OgreSimpleSpline.h"
//OGRE_END

#include "cymo_precompiler.h"

#include <QVector>

class QString;

namespace CYMO	
{

	class RobotAnimation;

	//Robot
	class Robot
	{
	public:
		void activate(bool active);
		void add_animation(const QString &animation_name, bool loop, float anim_time_over_real_time = 1.0);
		void add_path_point(const Ogre::Vector3 &point);
		bool is_active() const { return _active; }
		void set_walk_speed(float meter_per_second);
	
	private:
		Robot(Ogre::Entity *entity);
		virtual ~Robot();

	private:
		void _create();
		void _update(float elapsed_time);

	private:
		bool _active;
		bool _created;
		QVector<RobotAnimation *> _animations;
		Ogre::Entity *_entity;
		float _path_len;
		float _path_time;
		float _walk_speed;
		Ogre::SimpleSpline _spline;

		friend class RobotService;
	};

}

#endif //CYMO_ROBOT_H