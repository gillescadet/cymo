//Gilles Cadet (April 2010)

#ifndef CYMO_REACTOR_H
#define CYMO_REACTOR_H

#include "cymo_precompiler.h"

#include <QObject>
#include <QString>

namespace Ogre
{
	class Entity;
}

namespace CYMO
{
	
	//Reactor
	class Reactor : public QObject
	{	

		Q_OBJECT

	public:
		Ogre::Entity *entity() const { return _entity; }
		const QString &type() const { return _type; }

	protected:
		Reactor(Ogre::Entity *entity, const QString &type);
		virtual ~Reactor();

	protected: //overriden from QOject
		bool event(QEvent *event);

	protected:
		virtual void _on_action() = 0;

	private:
		Ogre::Entity *_entity;
		QString _type;

		friend class ReactorFactory;
	};

}

#endif //CYMO_REACTOR_H