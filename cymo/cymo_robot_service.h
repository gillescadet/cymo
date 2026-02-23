//Gilles Cadet (March 2010)

#ifndef CYMO_ROBOT_SERVICE_H
#define CYMO_ROBOT_SERVICE_H

#include "cymo_precompiler.h"

#include "cymo_robot_service_interface.h"
#include "cymo_service.h"

#include <QHash>
#include <QSize>

namespace CYMO
{

	class RobotServiceWrapper;

	//RobotService
	class RobotService : public Service, public RobotServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		RobotServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:
		RobotService(const QString &name);
		virtual ~RobotService();

	private: //overriden from RobotServiceInterface	
		Robot *create_robot(Ogre::Entity *entity);
		void destroy_robot(Ogre::Entity *entity);
		Robot *get_robot(Ogre::Entity *entity);
		int get_robot_count();		

	private:
		void _clear();

	private:		
		RobotServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		QHash<Ogre::Entity *, Robot *> _robots;

		friend class ServiceManagerWorldPlugin;
	};

}

#endif //CYMO_ROBOT_SERVICE_H