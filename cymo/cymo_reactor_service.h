//Gilles Cadet (April 2010)

#ifndef CYMO_REACTOR_SERVICE_H
#define CYMO_REACTOR_SERVICE_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreVector3.h>
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_reactor_service_interface.h"
#include "cymo_service.h"

#include <QHash>
#include <QSize>

namespace Ogre
{
	class Entity;
}

namespace CYMO
{

	class ReactorFactory;
	class ReactorServiceWrapper;

	//ReactorService
	class ReactorService : public Service, public ReactorServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		ReactorServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:			
		ReactorService(const QString &name);
		virtual ~ReactorService();

	private: //overriden from ReactorServiceInterface	
		Reactor *create_reactor(Ogre::Entity *entity, QString type);		
		void destroy_reactor(Ogre::Entity *entity);

	private:
		void _clear();

	private:		
		ReactorServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		QHash<Ogre::Entity *, Reactor *> _reactors;
		ReactorFactory *_reactor_factory;
		friend class ServiceManagerWorldPlugin;
	};

}

#endif //CYMO_REACTOR_SERVICE_H