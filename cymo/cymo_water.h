//Gilles Cadet (February 2010)

#ifndef CYMO_WATER_H
#define CYMO_WATER_H

#include "cymo_precompiler.h"

namespace CYMO
{

	class Mirror;

	//Water
	class Water
	{
	public:
		bool create();
		float get_altitude() const { return _altitude; }
		void set_altitude(float altitude) { _altitude = altitude; }
		void set_visibility(bool visible);

	private:
		Water();
		virtual ~Water();

	private:
		Ogre::Entity *_water_entity;
		float _altitude;
		Mirror *_mirror;

		friend class EnvironmentServiceData;
	};

}

#endif //CYMO_WATER_H