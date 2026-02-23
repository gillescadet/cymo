//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreMeshManager.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_BEGIN

#include "cymo_message_component.h"

#include "cymo_screen_service_interface.h"
#include "cymo_title_screen.h"
#include "cymo_widget_screen.h"
#include "cymo_world.h"
#include "cymo_world_ui.h"

using namespace CYMO;

#define USE_TITLE_SCREEN

//MessageComponent

MessageComponent::MessageComponent(int id, MessageHistoricController *controller) :
_controller(controller)
{
	_widget = "message#" + qNum(id);
	//message screen
	QString mesh_name = "message_screen_mesh_" + _widget;
	Ogre::MeshManager::getSingleton().createPlane(mesh_name.toStdString(), 
		Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, Ogre::Plane(Ogre::Vector3::NEGATIVE_UNIT_Z, 0), 0.8f, 0.1f);				
	_entity = World::instance()->_get_scene_manager()->createEntity(mesh_name.toStdString());
	_node = World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();	
	_node->attachObject(_entity);
#ifdef USE_TITLE_SCREEN
	_screen = World::instance()->screen_service()->create_title_screen(_widget, QString::fromStdString(_entity->getName()), QSize(512, 64), false);
#else
	KeyValueList params;
	params.insert("class", "Message");
	WorldUI::instance()->create_widget(_widget, params);
	_screen = World::instance()->screen_service()->create_widget_screen(_widget, QString::fromStdString(_entity->getName()), QSize(512, 128), false);
#endif
	_screen->add_listener(this);
}

MessageComponent::~MessageComponent()
{
	_node->detachAllObjects();		
	World::instance()->screen_service()->destroy_screen(_screen->name());
	World::instance()->_get_scene_manager()->destroySceneNode(_node);
	World::instance()->_get_scene_manager()->destroyEntity(_entity);		
	//World::instance()->_get_scene_manager()->destroyMesh("messenger_screen_mesh");
#ifndef USE_TITLE_SCREEN
	WorldUI::instance()->destroy_widget(_widget);
#endif
}

void MessageComponent::show(const QString text, int index)
{	
	_current_index = index;
#ifdef USE_TITLE_SCREEN
	static_cast<TitleScreen *>(_screen)->set_title('[' + qNum(index+1) + "] " + text, false);
#else
	WorldUI::instance()->active_widget(_widget, "set_message", KeyValueList("text", text));
#endif
	if (!is_visible())	
		_screen->show();
}

Ogre::Entity *MessageComponent::get_entity()
{
	return _entity;
}

Ogre::Node *MessageComponent::get_node()
{
	return _node;
}

void MessageComponent::hide()
{
	if (is_visible())
		_screen->hide();
}

bool MessageComponent::is_visible() const
{
	return _screen->is_visible();
}

void MessageComponent::on_click(Screen *screen)
{
	if (_controller)
		_controller->set_historic_index(_current_index);
}