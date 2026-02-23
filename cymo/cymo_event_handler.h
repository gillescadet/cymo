//Gilles Cadet (March 2010)

#ifndef CYMO_EVENT_HANDLER_H
#define CYMO_EVENT_HANDLER_H

#include "cymo_precompiler.h"

namespace Ogre
{
	class Entity;
}

class QObject;

namespace CYMO
{

	//EventHandler
	class EventHandler
	{
	public:
		EventHandler(Ogre::Entity *entity, QObject *object, bool focusable) : _entity(entity), _object(object), _focusable(focusable) {}
		virtual ~EventHandler() {}

	public:	
		Ogre::Entity *entity() {  return _entity; }
		bool is_focusable() { return _focusable; }
		QObject *object() { return _object; }

	private:
		Ogre::Entity *_entity;
		QObject *_object;
		bool _focusable;
	};

}

#endif //CYMO_EVENT_HANDLER_H