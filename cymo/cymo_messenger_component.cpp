//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreMeshManager.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_BEGIN

#include "cymo_messenger_component.h"

#include "cymo_screen_service_interface.h"
#include "cymo_widget_screen.h"
#include "cymo_world.h"

using namespace CYMO;

//MessengerComponent

MessengerComponent::MessengerComponent()
{
	//messenger screen
	Ogre::MeshManager::getSingleton().createPlane("messenger_screen_mesh", 
		Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, Ogre::Plane(Ogre::Vector3::NEGATIVE_UNIT_Z, 0), 0.8f, 0.2f);				
	_entity = World::instance()->_get_scene_manager()->createEntity("messenger_screen_mesh");
	_node = World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();	
	_node->attachObject(_entity);
	_screen = World::instance()->screen_service()->create_widget_screen("messenger3d", QString::fromStdString(_entity->getName()), QSize(512, 128), true);
	_screen->set_custom_material("title_copper");
}

MessengerComponent::~MessengerComponent()
{
	_node->detachAllObjects();		
	World::instance()->screen_service()->destroy_screen(_screen->name());
	World::instance()->_get_scene_manager()->destroySceneNode(_node);
	World::instance()->_get_scene_manager()->destroyEntity(_entity);		
	//World::instance()->_get_scene_manager()->destroyMesh("messenger_screen_mesh");
}

void MessengerComponent::show()
{
	if (!is_visible())
		_screen->show_immediatly();
}

Ogre::Entity *MessengerComponent::get_entity()
{
	return _entity;
}

Ogre::Node *MessengerComponent::get_node()
{
	return _node;
}

void MessengerComponent::hide()
{
	if (is_visible())
		_screen->hide();
}

bool MessengerComponent::is_visible() const
{
	return _screen->is_visible();
}