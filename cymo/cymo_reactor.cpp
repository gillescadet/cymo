//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
//OGRE_END


#include "cymo_reactor.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_world.h"

#include <QEvent>

using namespace CYMO;

//Reactor

Reactor::Reactor(Ogre::Entity *entity, const QString &type) :
_entity(entity),
_type(type)
{
	World::instance()->_add_event_handler(_entity, this, false);
	_entity->setVisible(true);
	World::instance()->visibility_service()->track_entity(_entity);
	_entity->getWorldBoundingBox(true); //force compute
}

Reactor::~Reactor()
{
	World::instance()->_remove_event_handler(_entity);
	World::instance()->visibility_service()->untrack_entity(_entity);
}

bool Reactor::event(QEvent *event)
{
	if (event->type() == QEvent::MouseButtonDblClick) {
		_on_action();
		event->accept();
	}
	return QObject::event(event);}
