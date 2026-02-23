//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreSubEntity.h"
//OGRE_END

#include "cymo_node_template_manager.h"
#include "cymo_world.h"

#include <QtDebug>

using namespace CYMO;

//NodeTemplateManager

template<>
NodeTemplateManager *Singleton<NodeTemplateManager>::_instance = NULL;

NodeTemplateManager::NodeTemplateManager()
{
}

NodeTemplateManager::~NodeTemplateManager()
{
	for (QHash<QString, Ogre::SceneNode *>::iterator it = _templates.begin(); it != _templates.end(); ++it)
		destroy_node(it.value());
}

bool NodeTemplateManager::create_template(const QString &name, Ogre::SceneNode *node)
{
	if (_templates.contains(name)) {
		qWarning() << "[NodeTemplateManager::create_template] a template nammed " + name + " already exist";
		return false;
	}
	_templates.insert(name, node);
	Ogre::SceneNode *parent_node = node->getParentSceneNode();
	if (parent_node)
		parent_node->removeChild(node);	
	return true;
}

void NodeTemplateManager::destroy_node(Ogre::SceneNode *node) const
{
	if (node) {				
		QVector<Ogre::Entity *> entities;
		fill_node_entities(node, entities);
		for (int i = 0; i < entities.size(); i++)
			World::instance()->_get_scene_manager()->destroyEntity(entities[i]);
		Ogre::SceneNode *parent_node = node->getParentSceneNode();
		if (parent_node)
			parent_node->removeChild(node);
		node->removeAndDestroyAllChildren();
		World::instance()->_get_scene_manager()->destroySceneNode(node);
	}
}

void NodeTemplateManager::destroy_template(const QString &name)
{
	Ogre::SceneNode *node = _templates.value(name);
	if (node) {
		destroy_node(node);
		_templates.remove(name);
	}
}

void NodeTemplateManager::fill_node_entities(Ogre::SceneNode *node, QVector<Ogre::Entity *> &entities) const
{
	Ogre::SceneNode::ObjectIterator oi = node->getAttachedObjectIterator();
	while (oi.hasMoreElements()) {
		Ogre::MovableObject *object = oi.getNext();
		if (object->getMovableType() == Ogre::EntityFactory::FACTORY_TYPE_NAME) {
			Ogre::Entity *entity = static_cast<Ogre::Entity *>(object);
			entities.append(entity);
		}
	}
	Ogre::SceneNode::ChildNodeIterator ci = node->getChildIterator();
	while (ci.hasMoreElements()) {
		Ogre::SceneNode *child_node = static_cast<Ogre::SceneNode *>(ci.getNext());
		fill_node_entities(child_node, entities);
	}
}

void NodeTemplateManager::copy_node(Ogre::SceneNode *node, Ogre::SceneNode *new_node, const QString &suffix) const
{
	//copy transformations
	new_node->setPosition(node->getPosition());
	new_node->setOrientation(node->getOrientation());
	new_node->setScale(node->getScale());
	//copy entities
	Ogre::SceneNode::ObjectIterator oi = node->getAttachedObjectIterator();
	while (oi.hasMoreElements()) {
		Ogre::MovableObject *object = oi.getNext();
		if (object->getMovableType() == Ogre::EntityFactory::FACTORY_TYPE_NAME) {
			Ogre::Entity *entity = static_cast<Ogre::Entity *>(object);
			Ogre::Entity *new_entity = World::instance()->_get_scene_manager()->createEntity(entity->getName() + suffix.toStdString(), entity->getMesh()->getName());
			new_node->attachObject(new_entity);
		}
	}
	//copy child nodes
	Ogre::SceneNode::ChildNodeIterator ci = node->getChildIterator();
	while (ci.hasMoreElements()) {
		Ogre::SceneNode *child_node = static_cast<Ogre::SceneNode *>(ci.getNext());
		Ogre::SceneNode *new_child_node = new_node->createChildSceneNode(child_node->getName() + suffix.toStdString());		
		copy_node(child_node, new_child_node, suffix);
	}
}

Ogre::SceneNode *NodeTemplateManager::apply_template(const QString &name, const QString &suffix, Ogre::SceneNode *new_node)
{
	Ogre::SceneNode *node = _templates.value(name);
	if (!node) {
		qWarning() << "[NodeTemplateManager::create_template] template " + name + " do not exist";
		return NULL;
	}
	if (!new_node)
		new_node = World::instance()->_get_scene_manager()->createSceneNode(node->getName() + suffix.toStdString());
	copy_node(node, new_node, suffix);
	return new_node;
}