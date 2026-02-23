//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreQuaternion.h"
//OGRE_END

#include "cymo_math3d.h"

using namespace CYMO;

float Math3d::angle_diff(float angle_to, float angle_from)
{
	angle_from = clamp_angle_to_trigo(angle_from);
	angle_to = clamp_angle_to_trigo(angle_to);
	if (angle_to < angle_from)
		angle_to += Ogre::Math::TWO_PI;
	float angle = angle_to - angle_from;
	if (angle > Ogre::Math::PI)
		angle -= Ogre::Math::TWO_PI;
	if (!is_angle_equal(angle_from + angle, angle_to)) {
		Q_ASSERT_X(is_angle_equal(angle_from + angle, angle_to), "Math3d::angle_diff", "bad math");
	}
	Q_ASSERT_X(fabs(angle) < Ogre::Math::PI, "Math3d::angle_diff", "too big angle");
	return angle;
}

float Math3d::is_angle_equal(float angle1, float angle2)
{
	const float diff = fabs(clamp_angle_to_trigo(angle1) - clamp_angle_to_trigo(angle2));
	return diff < 0.00001f || diff > Ogre::Math::TWO_PI - 0.00001f;
}

float Math3d::is_angle_lower_than(float angle1, float angle2)
{
	return angle_diff(angle1, angle2) < 0;
}

float Math3d::is_angle_greater_than(float angle1, float angle2)
{
	return angle_diff(angle1, angle2) > 0;
}

float Math3d::clamp_angle_to_trigo(float angle)
{
	angle = fmod(angle, Ogre::Math::TWO_PI);
	return angle < 0 ? angle + Ogre::Math::TWO_PI : angle;
}

float Math3d::clamp_angle_to_range(float angle, float min_angle, float max_angle)
{
#if 0
	angle = clamp_angle_to_trigo(angle);
	min_angle = clamp_angle_to_trigo(min_angle);
	max_angle = clamp_angle_to_trigo(max_angle);
	angle = angle < min_angle ? angle + Ogre::Math::TWO_PI : angle;
	max_angle = max_angle < min_angle ? max_angle + Ogre::Math::TWO_PI : max_angle;
	angle = Ogre::Math::Clamp(angle, min_angle, max_angle);
#else //check that
	angle = clamp_angle_to_trigo(angle);
	min_angle = clamp_angle_to_trigo(min_angle);
	max_angle = clamp_angle_to_trigo(max_angle);
	if (is_angle_lower_than(angle, min_angle))
		angle = min_angle;
	if (is_angle_greater_than(angle, max_angle))
		angle = max_angle;
#endif
	return clamp_angle_to_trigo(angle);
}

Ogre::Quaternion Math3d::get_orientation_from_angles(const Ogre::Vector2 &angles, const Ogre::Vector3 &normalised_forward, const Ogre::Vector3 &normalised_up)
{
	const Ogre::Vector3 normalised_direction = get_direction_from_angles(angles, normalised_forward, normalised_up);
	return get_orientation_from_direction(normalised_direction, normalised_up);
}

Ogre::Quaternion Math3d::get_orientation_from_direction(const Ogre::Vector3 &normalised_direction, const Ogre::Vector3 &normalised_up)
{
	const Ogre::Vector3 right = normalised_direction.crossProduct(normalised_up);
	const Ogre::Vector3 up = right.crossProduct(normalised_direction);
	Ogre::Quaternion q;
	q.FromAxes(right, up, normalised_direction);
	return q;
}

Ogre::Vector3 Math3d::get_direction_from_angles(const Ogre::Vector2 &angles, const Ogre::Vector3 &normalised_forward, const Ogre::Vector3 &normalised_up)
{
	const Ogre::Vector3 right = normalised_forward.crossProduct(normalised_up);
	const Ogre::Vector3 up = right.crossProduct(normalised_forward);
#if 0
	Ogre::Quaternion q_forward, q_yaw, q_pitch;
	q_forward.FromAxes(right, up,  normalised_forward);
	q_yaw.FromAngleAxis(Ogre::Radian(angles.x), Ogre::Vector3::UNIT_Y);
	q_pitch.FromAngleAxis(Ogre::Radian(angles.y), Ogre::Vector3::UNIT_X);
	return (q_forward * q_yaw * q_pitch).zAxis();
#else
	const float angle_from_right = clamp_angle_to_trigo(angles.x + Ogre::Math::HALF_PI);
	const float right_distance = tan(-angles.x);
	const float up_distance = sqrt(right_distance * right_distance + 1) * tan(-angles.y);
	Ogre::Vector3 new_direction;
	if (angle_from_right < Ogre::Math::PI)
		new_direction = normalised_forward + right * right_distance + up * up_distance;
	else
		new_direction = -normalised_forward - right * right_distance + up * up_distance;
	new_direction.normalise();
	return new_direction;
#endif
}

Ogre::Vector2 Math3d::get_angles_from_direction(const Ogre::Vector3 &normalised_direction, const Ogre::Vector3 &normalised_forward, const Ogre::Vector3 &normalised_up)
{
	const Ogre::Vector3 right = normalised_forward.crossProduct(normalised_up);
	const Ogre::Vector3 up = right.crossProduct(normalised_forward);
	const float right_distance = normalised_direction.dotProduct(right);
	const float up_distance = normalised_direction.dotProduct(up);	
	Ogre::Vector2 angles;
	if (fabs(up_distance) > 0.999f) { //avoid gimbal lock
		angles.x = 0;
		angles.y = up_distance > 0 ? Ogre::Math::HALF_PI : -Ogre::Math::HALF_PI;
	}
	else {
		float projected_right_distance = right_distance / sqrt(1 - up_distance * up_distance);
		//Q_ASSERT_X(projected_right_distance >= -1.0f && projected_right_distance <= 1.0f, "Math3d::get_angles_from_direction", "bad math");
		projected_right_distance = Ogre::Math::Clamp(projected_right_distance, -1.0f, 1.0f);
		angles.x = asin(projected_right_distance);
		angles.y = asin(up_distance);
	}
	angles = Ogre::Math::TWO_PI - angles;
	if (normalised_direction.dotProduct(normalised_forward) < 0)
		angles.x = Ogre::Math::PI - angles.x;	
	angles.x = clamp_angle_to_trigo(angles.x);
	angles.y = clamp_angle_to_trigo(angles.y);
	return angles;
}

float Math3d::lerp_angles(float one_minus_alpha_angle, float alpha_angle, float alpha)
{
	one_minus_alpha_angle = clamp_angle_to_trigo(one_minus_alpha_angle);
	alpha_angle = clamp_angle_to_trigo(alpha_angle);
	//interpolate with shortest difference
	if (fabs(one_minus_alpha_angle - alpha_angle) < Ogre::Math::PI)
		return (1 - alpha) * one_minus_alpha_angle + alpha * alpha_angle;
	if (one_minus_alpha_angle < alpha_angle) 
		return fmod((1 - alpha) * (one_minus_alpha_angle + Ogre::Math::TWO_PI) + alpha * alpha_angle, Ogre::Math::TWO_PI);
	return fmod((1 - alpha) * one_minus_alpha_angle + alpha * (alpha_angle + Ogre::Math::TWO_PI), Ogre::Math::TWO_PI);
}
