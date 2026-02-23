//Gilles Cadet (October 2009)

#ifndef OGRE_ENTITY_DATA_MANAGER_H
#define OGRE_ENTITY_DATA_MANAGER_H

#include "cymo_graphics.h"

#include <QHash>
#include <QVector>

#include "OgreHardwareVertexBuffer.h"

namespace Ogre
{
	class Entity;
}

namespace CYMO
{

	class OgreEntityData;
	
	//OgreEntityDataManager
	class CYMO_GRAPHICS_API OgreEntityDataManager
	{
	public:
		OgreEntityDataManager();
		virtual ~OgreEntityDataManager();

	public:
		void clear();
		OgreEntityData *find_entity_data(Ogre::Entity *entity);
		OgreEntityData *get_entity_data(Ogre::Entity *entity, const QVector<Ogre::VertexElementSemantic> *sem_filters = NULL);
		void release_entity_data(OgreEntityData *entity_data);

	private:
		QHash<Ogre::Entity *, OgreEntityData *> _entities;
	};

}

#endif //OGRE_ENTITY_DATA_MANAGER_H