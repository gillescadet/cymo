//Gilles Cadet (November 2009)

#ifndef CYMO_OGRE_DATASTREAM_H
#define CYMO_OGRE_DATASTREAM_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreQuaternion.h"
#include "OgreVector2.h"
#include "OgreVector3.h"
#include "OgreVector4.h"
//OGRE_END

#include "cymo_graphics.h"

class QDataStream;

CYMO_GRAPHICS_API QDataStream & operator << (QDataStream &ds, const Ogre::Vector2 &v);
CYMO_GRAPHICS_API QDataStream & operator >> (QDataStream &ds, Ogre::Vector2 &v);

CYMO_GRAPHICS_API QDataStream & operator << (QDataStream &ds, const Ogre::Vector3 &v);
CYMO_GRAPHICS_API QDataStream & operator >> (QDataStream &ds, Ogre::Vector3 &v);

CYMO_GRAPHICS_API QDataStream & operator << (QDataStream &ds, const Ogre::Vector4 &v);
CYMO_GRAPHICS_API QDataStream & operator >> (QDataStream &ds, Ogre::Vector4 &v);

CYMO_GRAPHICS_API QDataStream & operator << (QDataStream &ds, const Ogre::Quaternion &q);
CYMO_GRAPHICS_API QDataStream & operator >> (QDataStream &ds, Ogre::Quaternion &q);

#endif //CYMO_OGRE_DATASTREAM_H