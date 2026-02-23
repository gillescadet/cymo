//Gilles Cadet (April 2010)

#ifndef CYMO_MATH3D_H
#define CYMO_MATH3D_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector2.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_graphics.h"

namespace CYMO
{

	//Math3D
	class CYMO_GRAPHICS_API Math3d
	{
	public:
		static float Math3d::is_angle_equal(float angle1, float angle2);
		static float Math3d::is_angle_lower_than(float angle1, float angle2);
		static float Math3d::is_angle_greater_than(float angle1, float angle2);
		static float Math3d::angle_diff(float angle_to, float angle_from);
		static float Math3d::clamp_angle_to_trigo(float angle);
		static float Math3d::clamp_angle_to_range(float angle, float min_angle, float max_angle);
		static Ogre::Quaternion get_orientation_from_angles(const Ogre::Vector2 &angles, const Ogre::Vector3 &normalised_forward, const Ogre::Vector3 &normalised_up = Ogre::Vector3::UNIT_Y);
		static Ogre::Quaternion get_orientation_from_direction(const Ogre::Vector3 &normalised_direction, const Ogre::Vector3 &normalised_up = Ogre::Vector3::UNIT_Y);
		static Ogre::Vector3 get_direction_from_angles(const Ogre::Vector2 &angles, const Ogre::Vector3 &normalised_forward, const Ogre::Vector3 &normalised_up = Ogre::Vector3::UNIT_Y);
		static Ogre::Vector2 get_angles_from_direction(const Ogre::Vector3 &normalised_direction, const Ogre::Vector3 &normalised_forward, const Ogre::Vector3 &normalised_up = Ogre::Vector3::UNIT_Y);		
		static float Math3d::lerp_angles(float one_minus_alpha_angle, float alpha_angle, float alpha);
	};

}

#endif //CYMO_MATH3D_H