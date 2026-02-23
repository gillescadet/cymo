//Gilles Cadet (April 2010)

#ifndef CYMO_TELEPORTATION_REACTOR_H
#define CYMO_TELEPORTATION_REACTOR_H

#include "cymo_precompiler.h"

#include "cymo_reactor.h"

namespace CYMO
{

	class Zone;
	
	//TeleportationReactor
	class TeleportationReactor : public Reactor
	{	
	public:
		Zone *zone();

	protected:
		TeleportationReactor(Ogre::Entity *entity, const QString &type);
		virtual ~TeleportationReactor();

	protected: //overriden from Reactor
		void _on_action();

	private:
		Zone *_zone;

		friend class ReactorFactory;
	};

}

#endif //CYMO_TELEPORTATION_REACTOR_H