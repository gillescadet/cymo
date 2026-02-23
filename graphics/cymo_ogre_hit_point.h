//Gilles Cadet (August 2009)

#ifndef CYMO_OGRE_HIT_POINT_H
#define CYMO_OGRE_HIT_POINT_H

#include "cymo_graphics.h"

#include "OgreVector2.h"
#include "OgreVector3.h"

namespace Ogre
{
	Entity;
}

namespace CYMO
{

	//OgreHitPoint
	class CYMO_GRAPHICS_API OgreHitPoint
	{
	public:
		static const Ogre::Real NO_HIT_POINT;

	public:
		OgreHitPoint() {}
		OgreHitPoint(Ogre::Entity *a_entity, Ogre::Real a_distance) : entity(a_entity), distance(a_distance) {}
		~OgreHitPoint() {}

	public:
		void clear() {
			entity = NULL;
			distance = NO_HIT_POINT;
			tex_coords = Ogre::Vector2::ZERO;
			position = Ogre::Vector3::ZERO;
		}
		bool has_impact() const { return distance != NO_HIT_POINT; }

	public:
		Ogre::Vector3 position;		
		Ogre::Real distance;		
		Ogre::Vector2 tex_coords;		
		Ogre::Entity *entity;
	};

}

#endif //CYMO_OGRE_HIT_POINT_H