//Gilles Cadet (February 2010)

#ifndef CYMO_ENVIRONMENT_SERVICE_INTERFACE_H
#define CYMO_ENVIRONMENT_SERVICE_INTERFACE_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreColourValue.h"
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_service.h"

namespace CYMO
{

	//EnvironmentType
	enum EnvironmentType
	{
		ET_NONE		= 0,
		ET_SKY		= 1 << 0,
		ET_TERRAIN	= 1 << 1,
		ET_WATER	= 1 << 2,
		ET_ALL		= (1 << 3) - 1
	};

	//EnvironmentServiceInterface
	class EnvironmentServiceInterface : public ServiceInterface
	{
	public:
		virtual void create_sky(KeyValueList params) = 0;
		virtual void create_terrain(KeyValueList params) = 0;
		virtual void create_water(KeyValueList params) = 0;
		virtual int get_visibility() = 0;
		virtual void set_ambient_light(Ogre::ColourValue color) = 0;
		virtual void set_background_color(Ogre::ColourValue color) = 0;		
		virtual int set_visibility(int visibility_mask) = 0;
	};

}

#endif //CYMO_ENVIRONMENT_SERVICE_INTERFACE_H
