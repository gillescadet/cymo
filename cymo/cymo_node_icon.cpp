//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_node_icon.h"

#include <QEvent>

using namespace CYMO;

//NodeIcon

NodeIcon::NodeIcon(const QString &name, Ogre::SceneNode *node, bool indicator) : Icon(name, indicator),
_icon_node(node)
{		
	Ogre::SceneNode *parent_node = _icon_node->getParentSceneNode();
	if (parent_node)
		parent_node->removeChild(_icon_node);
}

NodeIcon::~NodeIcon()
{
}

Ogre::SceneNode *NodeIcon::_get_icon_node()
{
	return _icon_node;
}

bool NodeIcon::event(QEvent* event)
{
	return Icon::event(event);
}

void NodeIcon::update(float delta_time)
{
	Icon::update(delta_time);
}