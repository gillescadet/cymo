//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_mesh_icon.h"
#include "cymo_world.h"

#include <QEvent>

using namespace CYMO;

//Icon

MeshIcon::MeshIcon(const QString &name, const QString &mesh_name, bool indicator) : Icon(name, indicator),
_mesh_name(mesh_name)
{
}

MeshIcon::~MeshIcon()
{
}

Ogre::SceneNode *MeshIcon::_get_icon_node()
{
	Ogre::Entity *entity = World::instance()->_get_scene_manager()->createEntity(QString(icon_name() + "_icon_entity").toStdString(), _mesh_name.toStdString());
	Ogre::SceneNode *node = World::instance()->_get_scene_manager()->createSceneNode(QString(icon_name() + "_icon_node").toStdString());
	node->attachObject(entity);
	return node;
}