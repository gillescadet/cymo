//Gilles Cadet (April 2010)

#ifndef CYMO_MESSENGER_COMPONENT_H
#define CYMO_MESSENGER_COMPONENT_H

#include "cymo_precompiler.h"

namespace Ogre
{
	class Entity;
	class SceneNode;
	class Vector3;
}

namespace CYMO
{

	class WidgetScreen;

	//MessengerComponent
	class MessengerComponent
	{
	public:
		MessengerComponent();
		virtual ~MessengerComponent();

	public:
		Ogre::Entity *get_entity();
		Ogre::Node *get_node();
		void hide();
		bool is_visible() const;
		void show();		

	private:
		Ogre::SceneNode *_node;
		Ogre::Entity *_entity;
		WidgetScreen *_screen;
	};

}

#endif //CYMO_MESSENGER_COMPONENT_H