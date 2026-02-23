//Gilles Cadet (May 2010)

#include "cymo_checkpoint.h"

using namespace CYMO;

//Checkpoint

Checkpoint::Checkpoint(const QString &name, const QString &scene, const QString &zone, Ogre::Vector3 position, float radius) :
_name(name),
_scene(scene),
_zone(zone),
_position(position),
_radius(radius)
{
}

Checkpoint::~Checkpoint()
{
}

Ogre::Vector3 Checkpoint::get_random_point(Ogre::Vector3 mask_vector) const
{
	const static float inv_rand = 1.0f / RAND_MAX;
	Ogre::Vector3 new_pos;
	for (int k = 0; k < 3; k++)
		new_pos[k] = _position[k] + (-0.5 + rand() * inv_rand) * _radius * mask_vector[k];
	return new_pos;
}