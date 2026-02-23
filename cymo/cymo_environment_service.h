//Gilles Cadet (February 2010)

#ifndef CYMO_ENVIRONMENT_SERVICE_H
#define CYMO_ENVIRONMENT_SERVICE_H

#include "cymo_precompiler.h"

#include "cymo_environment_service_interface.h"
#include "cymo_service.h"

namespace CYMO
{

	class EnvironmentServiceData;
	class EnvironmentServiceWrapper;

	//EnvironmentService
	class EnvironmentService : public Service, public EnvironmentServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		void pre_update(float elapsed_time);
		EnvironmentServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:
		EnvironmentService(const QString &name);
		virtual ~EnvironmentService();

	private: //overriden from NetEnvironmentInterface	
		void create_sky(KeyValueList params);
		void create_terrain(KeyValueList params);
		void create_water(KeyValueList params);
		void set_ambient_light(Ogre::ColourValue color);
		void set_background_color(Ogre::ColourValue color);
		int get_visibility();
		int set_visibility(int visibility_mask);

	private:
		void _clear();

	private:		
		EnvironmentServiceData *_d;
		EnvironmentServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		bool _create_sky;
		bool _create_terrain;
		bool _create_water;
		KeyValueList _sky_params;
		KeyValueList _terrain_params;
		KeyValueList _water_params;
		Ogre::ColourValue _ambient_light;
		Ogre::ColourValue _background_color;
		int _visibility_mask;

		friend class ServiceManagerWorldPlugin;
	};

}

#endif //CYMO_ENVIRONMENT_SERVICE_H