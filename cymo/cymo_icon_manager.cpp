//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreMeshManager.h"
//OGRE_END

#include "cymo_icon_manager.h"

#include "cymo_icon.h"
#include "cymo_arrow_icon.h"
#include "cymo_info_icon.h"
#include "cymo_node_icon.h"
#include "cymo_note_icon.h"
#include "cymo_top_icon.h"

#include <QtDebug>

using namespace CYMO;

//IconManager

template<>
IconManager *Singleton<IconManager>::_instance = NULL;

IconManager::IconManager()
{
	Ogre::MeshManager::getSingleton().createPlane("icon_title_mesh", 
			Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, Ogre::Plane(Ogre::Vector3::NEGATIVE_UNIT_Z, 0), 2.0f, 0.5f);
}

IconManager::~IconManager()
{
	for (QHash<QString, Icon *>::iterator it = _icons.begin(); it != _icons.end(); ++it)
		delete it.value();
}

Icon *IconManager::create_icon(const QString &name, const QString &type, bool indicator, Ogre::SceneNode *node)
{
	if (_icons.contains(name)) {
		qDebug() << "[IconManager::create_icon] icon " + name + " is alredy added";
		return NULL;
	}
	if (type == "mesh") {
		Icon *icon = new MeshIcon(name, "arrow.mesh", indicator);
		_icons.insert(name, icon);
		return icon;
	}
	if (type == "arrow") {
		Icon *icon = new ArrowIcon(name, "arrow.mesh", indicator);
		_icons.insert(name, icon);
		return icon;
	}
	if (type == "info") {
		Icon *icon = new InfoIcon(name, "prefab_sphere.mesh", indicator);
		_icons.insert(name, icon);
		return icon;
	}
	if (type == "note") {
		Icon *icon = new NoteIcon(name, "note_double.mesh", indicator);
		_icons.insert(name, icon);
		return icon;
	}
	if (type == "node") {
		Icon *icon = new NodeIcon(name, node, indicator);
		_icons.insert(name, icon);
		return icon;
	}
	if (type == "top") {
		Icon *icon = new TopIcon(name, node, indicator);
		_icons.insert(name, icon);
		return icon;
	}
	qDebug() << "[IconManager::create_icon] unknown type " + type;
	return NULL;
}

void IconManager::destroy_icon(const QString &name)
{
	Icon *icon = _icons.value(name, NULL);
	if (icon) {
		_icons.remove(name);
		delete icon;
	}
}

Icon *IconManager::get_icon(const QString &name)
{
	return _icons.value(name);
}
