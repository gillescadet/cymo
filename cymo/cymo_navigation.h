//Gilles Cadet (March 2010)

#ifndef CYMO_NAVIGATION_H
#define CYMO_NAVIGATION_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreVector3.h>
//OGRE_END

#include "cymo_precompiler.h"

#include <QString>

namespace CYMO
{

	//Ground
	class Navigation
	{
	public:
		const QString &name() const { return _name; }
		const QString &scene() const { return _scene; }

	public:
		virtual float get_hit_point(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, Ogre::Vector3 *hit_point) = 0;
		virtual Ogre::Vector3 get_nearest_point(const Ogre::Vector3 &point) = 0;
		virtual float get_nearest_wall(const Ogre::Vector3 &point, float radius, Ogre::Vector3 *hit_point, Ogre::Vector3 *hit_normal) = 0;
		virtual QString get_zone_name(const Ogre::Vector3 &point) = 0;		
		virtual bool get_path(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, QVector<Ogre::Vector3> *mid_points) = 0;		
		virtual bool optimise_path(QVector<Ogre::Vector3> *mid_points) = 0;

	protected:
		Navigation(const QString &name, const QString &scene) : _name(name), _scene(scene) {}
		virtual ~Navigation() {}

	private:
		const QString _name;
		const QString _scene;

		friend class GroundService;
	};

}

#endif //CYMO_NAVIGATION_H