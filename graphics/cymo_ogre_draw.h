//Gilles Cadet (April 2010)

#ifndef CYMO_OGRE_DRAW_H
#define CYMO_OGRE_DRAW_H

#include "cymo_graphics.h"

#include <QString>

namespace Ogre
{
	class ManualObject;
	class Vector3;
}

namespace CYMO
{

	//OgreDraw
	class CYMO_GRAPHICS_API OgreDraw
	{
	public:
		static void draw_line(
			Ogre::ManualObject *object, 
			const Ogre::Vector3 &p1, 
			const Ogre::Vector3 &p2, 
			float line_width, 
			const Ogre::Vector3 &normalised_up_axis = Ogre::Vector3::UNIT_Y, 
			QString material = QString());
	};
}

#endif //CYMO_OGRE_DRAWI_H