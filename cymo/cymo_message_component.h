//Gilles Cadet (April 2010)

#ifndef CYMO_MESSAGE_COMPONENT_H
#define CYMO_MESSAGE_COMPONENT_H

#include "cymo_precompiler.h"
#include "cymo_message_historic.h"
#include "cymo_screen.h"

namespace Ogre
{
	class Entity;
	class SceneNode;
	class Vector3;
}

#include <QString>

namespace CYMO
{

	class Screen;

	//MessageComponent
	class MessageComponent : public ScreenListener
	{
	public:
		MessageComponent(int id, MessageHistoricController *controller);
		virtual ~MessageComponent();

	public:
		Ogre::Entity *get_entity();
		Ogre::Node *get_node();
		void hide();
		bool is_visible() const;
		void show(const QString text, int index);

	protected: //overridend from ScreenListener
		void on_click(Screen *screen);

	private:
		QString _widget;
		Ogre::SceneNode *_node;
		Ogre::Entity *_entity;
		Screen *_screen;
		int _current_index;
		MessageHistoricController *_controller;
	};

}

#endif //CYMO_MESSAGE_COMPONENT_H