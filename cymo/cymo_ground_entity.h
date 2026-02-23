//Gilles Cadet (March 2010)

#ifndef CYMO_GROUND_ENTITY_H
#define CYMO_GROUND_ENTITY_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreAxisAlignedBox.h>
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_ground.h"

namespace CYMO
{

	//GroundEntity
	class GroundEntity : public Ground
	{
	public: //overriden from Ground
		float get_height(Ogre::Vector3 point);
		bool is_on_ground(Ogre::Vector3 point);		

	protected:
		GroundEntity(const QString &name, const QString &scene, Ogre::Entity *entity);
		virtual ~GroundEntity();	

	private:
		Ogre::Entity *_entity;
		Ogre::AxisAlignedBox _box;

		friend class GroundService;
	};

}

#endif //CYMO_GROUND_ENTITY_H