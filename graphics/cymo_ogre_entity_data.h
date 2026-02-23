//Gilles Cadet (August 2009)

#ifndef CYMO_OGRE_ENTITY_DATA_H
#define CYMO_OGRE_ENTITY_DATA_H

#include "cymo_graphics.h"

#include <QVector>

#include "OgreHardwareVertexBuffer.h"

class Ogre::Entity;
class Ogre::Vector2;
class Ogre::Vector3;

namespace CYMO
{

	//OgreEntityData
	class CYMO_GRAPHICS_API OgreEntityData
	{
	public:
		Ogre::Entity *entity;
		size_t vertex_count;
		Ogre::Vector3* vertices;
		Ogre::Vector2* tex_coords;
		size_t index_count;
		unsigned long* indices;

	private:
		OgreEntityData(Ogre::Entity *aentity, const QVector<Ogre::VertexElementSemantic> *sem_filters = NULL);
		~OgreEntityData();

	private:
		QVector<Ogre::VertexElementSemantic> _sem_filters;
		int _ref_count;

		friend class OgreEntityDataManager;
	};

}

#endif //CYMO_OGRE_ENTITY_DATA_H