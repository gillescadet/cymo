//Gilles Cadet (October 2009)

#ifndef CYMO_OGRE_OVERLAY_H
#define CYMO_OGRE_OVERLAY_H

#include "cymo_graphics.h"

#include "OgreManualObject.h"

#include <QPointF>

namespace CYMO
{

	//OgreOverlay
	class CYMO_GRAPHICS_API OgreOverlay : public Ogre::ManualObject
	{
	public:
		OgreOverlay(const QString &name);
		virtual ~OgreOverlay();

	public:
		void draw_line(const Ogre::Vector3 &p1, const Ogre::Vector3 &p2);
		void draw_rect(const Ogre::AxisAlignedBox &box, bool filled = false);
		void draw_text(QPointF pos, const QString &text);
		void draw_texture(const Ogre::AxisAlignedBox &box, const QString &texture_name, bool transparent = false);

	};

}

#endif //CYMO_OGRE_OVERLAY_H