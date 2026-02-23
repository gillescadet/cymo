//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreEntity.h>
//OGRE_END

#include "cymo_ground_entity.h"

using namespace CYMO;

//GroundEntity

GroundEntity::GroundEntity(const QString &name, const QString &scene, Ogre::Entity *entity) : Ground(name, scene, false),
_entity(entity)
{
	_box = _entity->getWorldBoundingBox(true);
}

GroundEntity::~GroundEntity()
{
}

bool GroundEntity::is_on_ground(Ogre::Vector3 point)
{	
	return point.x >= _box.getMinimum().x && point.x <= _box.getMaximum().x && point.z >= _box.getMinimum().z && point.z <= _box.getMaximum().z;
}

float GroundEntity::get_height(Ogre::Vector3 point)
{
	return _box.getMaximum().y;
}