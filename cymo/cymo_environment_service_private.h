//Gilles Cadet (February 2010)

#ifndef CYMO_ENVIRONMENT_SERVICE_DATA_H
#define CYMO_ENVIRONMENT_SERVICE_DATA_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "Ogre.h"
#include "OgreTerrainSceneManager.h"
//OGRE_END

// ----------------------------------------------------------------------------
// Include the Hydrax plugin headers
// Main base headers (Hydrax.h) and especific headers (Noise/Water modules)
// ----------------------------------------------------------------------------
#include "Hydrax/Hydrax.h"
#include "Hydrax/Noise/Perlin/Perlin.h"
#include "Hydrax/Modules/ProjectedGrid/ProjectedGrid.h"

// ----------------------------------------------------------------------------
// Include the SkyX plugin headers
// ----------------------------------------------------------------------------
#include "SkyX/SkyX.h"

#include "cymo_ground.h"

#include <QSet>

namespace CYMO
{

	class KeyValueList;
	class Water;

	//EnvironmentServiceData
	class EnvironmentServiceData : public Hydrax::RttManager::RttListener, public Ground
	{
	public:
		EnvironmentServiceData(Ogre::SceneManager *scene_manager, Ogre::Camera *camera, Ogre::Viewport *viewport);
		virtual ~EnvironmentServiceData();

	public: //overriden from Hydrax::RttManager::RttListener
		void preRenderTargetUpdate(const Hydrax::RttManager::RttType& Rtt);
		void postRenderTargetUpdate(const Hydrax::RttManager::RttType& Rtt);

	public: //overriden from Ground
		bool is_on_ground(Ogre::Vector3 point);
		float get_height(Ogre::Vector3 point);

	public:
		void create(KeyValueList *sky_params, KeyValueList *terrain_params, KeyValueList *water_params);
		void set_visibility(bool sky, bool terrain, bool water);
		void update(float elapsed_time);

	private:
		void _update_environment_lighting();

	private:
		Ogre::Camera *_camera;
		Ogre::SceneManager *_scene_manager;
		Ogre::Viewport *_viewport;
		//Hydrax object
		Hydrax::Hydrax *_hydrax;
		Ogre::Entity *_hydrax_entity;
		bool _hydrax_enable;
		float _hydrax_altitude;
		float _hydrax_elapsed_time;
		Water *_water;
		float _hydrax_last_camera_yaw;
		float _hydrax_last_camera_pitch;
		//SkyX object
		SkyX::SkyX *_skyx;
		//Terrain object
		Ogre::TerrainSceneManager *_tsm;
		//misc
		SkyX::ColorGradient mWaterGradient;
		SkyX::ColorGradient mSunGradient;
		SkyX::ColorGradient mAmbientGradient;
	};

}

#endif //CYMO_ENVIRONMENT_SERVICE_DATA_H