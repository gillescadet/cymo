//Gilles Cadet (October 2009)

#include "cymo_ogre_entity_data_manager.h"

#include "cymo_ogre_entity_data.h"

using namespace CYMO;

//OgreEntityDataManager

OgreEntityDataManager::OgreEntityDataManager()
{
}

OgreEntityDataManager::~OgreEntityDataManager()
{
	clear();
}

void OgreEntityDataManager::clear()
{
	QList<OgreEntityData *> values = _entities.values();
	for (int i = 0; i < values.size(); i++)
		delete values[i];
	_entities.clear();
}

OgreEntityData *OgreEntityDataManager::find_entity_data(Ogre::Entity *entity)
{
	return _entities.value(entity, NULL);
}

OgreEntityData *OgreEntityDataManager::get_entity_data(Ogre::Entity *entity, const QVector<Ogre::VertexElementSemantic> *sem_filters)
{
	OgreEntityData *entity_data;
	QHash<Ogre::Entity *, OgreEntityData *>::iterator it = _entities.find(entity);
	if (it != _entities.end())
		entity_data = it.value();
	else
		entity_data = new OgreEntityData(entity, sem_filters);
	entity_data->_ref_count++;
	return entity_data;
}

void OgreEntityDataManager::release_entity_data(OgreEntityData *entity_data)
{
	QHash<Ogre::Entity *, OgreEntityData *>::iterator it = _entities.find(entity_data->entity);
	if (it != _entities.end()) {
		if (--entity_data->_ref_count == 0) {
			delete entity_data;
			_entities.erase(it);
		}
	}
}