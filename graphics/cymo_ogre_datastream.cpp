//Gilles Cadet (November 2009)

#include "cymo_ogre_datastream.h"

#include <QDataStream>

QDataStream &operator << (QDataStream &ds, const Ogre::Vector2 &v)
{
	ds << v[0];
	ds << v[1];
	return ds;
}

QDataStream &operator >> (QDataStream &ds, Ogre::Vector2 &v)
{
	ds >> v[0];
	ds >> v[1];
	return ds;
}

QDataStream &operator << (QDataStream &ds, const Ogre::Vector3 &v)
{
	ds << v[0];
	ds << v[1];
	ds << v[2];
	return ds;
}

QDataStream &operator >> (QDataStream &ds, Ogre::Vector3 &v)
{
	ds >> v[0];
	ds >> v[1];
	ds >> v[2];
	return ds;
}

QDataStream &operator << (QDataStream &ds, const Ogre::Vector4 &v)
{
	ds << v[0];
	ds << v[1];
	ds << v[2];
	ds << v[3];
	return ds;
}

QDataStream &operator >> (QDataStream &ds, Ogre::Vector4 &v)
{
	ds >> v[0];
	ds >> v[1];
	ds >> v[2];
	ds >> v[3];
	return ds;
}

QDataStream &operator << (QDataStream &ds, const Ogre::Quaternion &q)
{
	ds << q[0];
	ds << q[1];
	ds << q[2];
	ds << q[3];
	return ds;
}

QDataStream &operator >> (QDataStream &ds, Ogre::Quaternion &q)
{
	ds >> q[0];
	ds >> q[1];
	ds >> q[2];
	ds >> q[3];
	return ds;
}
