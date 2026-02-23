//Gilles Cadet (April 2010)

#ifndef CYMO_NAVIGATION_ENTITY_H
#define CYMO_NAVIGATION_ENTITY_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreAxisAlignedBox.h>
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_navigation.h"

namespace CYMO
{

	class NavigationEntityData;

	//NavigationEntity
	class NavigationEntity : public Navigation
	{
	public: //overriden from Ground
		float get_hit_point(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, Ogre::Vector3 *hit_point);
		Ogre::Vector3 get_nearest_point(const Ogre::Vector3 &point);
		float get_nearest_wall(const Ogre::Vector3 &point, float radius, Ogre::Vector3 *hit_point, Ogre::Vector3 *hit_normal);
		QString get_zone_name(const Ogre::Vector3 &point);		
		bool get_path(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, QVector<Ogre::Vector3> *mid_points);		
		bool optimise_path(QVector<Ogre::Vector3> *mid_points);

	protected:
		NavigationEntity(const QString &name, const QString &scene, Ogre::Entity *entity);
		virtual ~NavigationEntity();	

	private:
		void _create();

	private:
		Ogre::Entity *_entity;		
		NavigationEntityData *_d;
		bool _initialised;

		friend class GroundService;
	};

}

#endif //CYMO_NAVIGATION_ENTITY_H