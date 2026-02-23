//Gilles Cadet (April 2010)

#ifndef CYMO_CHAIR_REACTOR_H
#define CYMO_CHAIR_REACTOR_H

#include "cymo_precompiler.h"

#include "cymo_reactor.h"

namespace CYMO
{
	
	//ChairReactor
	class ChairReactor : public Reactor
	{	
	protected:
		ChairReactor(Ogre::Entity *entity, const QString &type);
		virtual ~ChairReactor();

	protected: //overriden from Reactor
		void _on_action();

		friend class ReactorFactory;
	};

}

#endif //CYMO_CHAIR_REACTOR_H