//Gilles Cadet (February 2010)

#include "cymo_environment_service_private.h"
#include "cymo_environment_service.h"

#include "cymo_archive_manager.h"
#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_ground_service_interface.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_water.h"
#include "cymo_world.h"
#include "cymo_zone_manager.h"

#include <QStringList>
#include <QtDebug>

namespace CYMO
{

	//EnvironmentServiceWrapper
	class EnvironmentServiceWrapper : public EnvironmentServiceInterface
	{
	public:
		EnvironmentServiceWrapper(AsynchronousMethodQueue *queue, EnvironmentService *service) : ami(queue, service) {}

	public:
		void create_sky(KeyValueList params)
		{
			ami.invoke(&EnvironmentServiceInterface::create_sky, params);
		}

		void create_terrain(KeyValueList params)
		{
			ami.invoke(&EnvironmentServiceInterface::create_terrain, params);
		}

		void create_water(KeyValueList params)
		{
			ami.invoke(&EnvironmentServiceInterface::create_water, params);
		}

		void set_ambient_light(Ogre::ColourValue color)
		{
			ami.invoke(&EnvironmentServiceInterface::set_ambient_light, color);
		}

		void set_background_color(Ogre::ColourValue color)
		{
			ami.invoke(&EnvironmentServiceInterface::set_background_color, color);
		}

		int get_visibility()
		{
			return ami.invoke(&EnvironmentServiceInterface::get_visibility);
		}

		int set_visibility(int visibility_mask)
		{
			return ami.invoke(&EnvironmentServiceInterface::set_visibility, visibility_mask);
		}

	private:
		AsynchronousMethodInvoker<EnvironmentServiceInterface> ami;
	};

}

using namespace CYMO;

//EnvironmentServiceData

EnvironmentServiceData::EnvironmentServiceData(Ogre::SceneManager *scene_manager, Ogre::Camera *camera, Ogre::Viewport *viewport) : Ground("terrain", "main", true),
_scene_manager(scene_manager),
_camera(camera),
_viewport(viewport),
_skyx(NULL),
_hydrax(NULL),
_hydrax_entity(NULL),
_hydrax_enable(false),
_water(NULL),
_tsm(NULL),
_hydrax_elapsed_time(0),
_hydrax_last_camera_yaw(FLT_MAX),
_hydrax_last_camera_pitch(FLT_MAX)
{
	// Color gradients
	// Water
	mWaterGradient = SkyX::ColorGradient();
	mWaterGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.058209,0.535822,0.779105)*0.4, 1));
	mWaterGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.058209,0.535822,0.729105)*0.3, 0.8));
	mWaterGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.058209,0.535822,0.679105)*0.25, 0.6));
	mWaterGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.058209,0.535822,0.679105)*0.2, 0.5));
	mWaterGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.058209,0.535822,0.679105)*0.1, 0.45));
	mWaterGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.058209,0.535822,0.679105)*0.025, 0));
	// Sun
	mSunGradient = SkyX::ColorGradient();
	mSunGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.8,0.75,0.55)*1.5, 1.0f));
	mSunGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.8,0.75,0.55)*1.4, 0.75f));
	mSunGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.8,0.75,0.55)*1.3, 0.5625f));
	mSunGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.6,0.5,0.2)*1.5, 0.5f));
	mSunGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.5,0.5,0.5)*0.25, 0.45f));
	mSunGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(0.5,0.5,0.5)*0.01, 0.0f));
	// Ambient
	mAmbientGradient = SkyX::ColorGradient();
	mAmbientGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(1,1,1)*1, 1.0f));
	mAmbientGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(1,1,1)*1, 0.6f));
	mAmbientGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(1,1,1)*0.6, 0.5f));
	mAmbientGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(1,1,1)*0.3, 0.45f));
	mAmbientGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(1,1,1)*0.1, 0.35f));
	mAmbientGradient.addCFrame(SkyX::ColorGradient::ColorFrame(Ogre::Vector3(1,1,1)*0.05, 0.0f));
}

EnvironmentServiceData::~EnvironmentServiceData()
{
	if (_skyx)
		delete _skyx;

	if (_hydrax) {
		delete _hydrax;		
		World::instance()->_get_scene_manager()->getRootSceneNode()->detachObject(_hydrax_entity);
		World::instance()->_get_scene_manager()->destroyEntity("water_entity");
	}	
	if (_water)
		delete _water;
}

void EnvironmentServiceData::_update_environment_lighting()
{
	Ogre::Light *sun_light = _scene_manager->getLight("sun");
	if (!sun_light)
		return;
	Ogre::SceneNode *node = sun_light->getParentSceneNode();
	if (node) //skyX does not support nodes for lights
		node->detachObject(sun_light);
	const Ogre::Vector3 sun_dir = _skyx->getAtmosphereManager()->getSunDirection();
	const Ogre::Vector3 sun_pos = _camera->getDerivedPosition() - sun_dir * _skyx->getMeshManager()->getSkydomeRadius();
	//sun_light->setDirection(light_dir);
	//it's better to mimic a point light for shader genericity: direction could be computed if needed
	sun_light->setPosition(sun_pos);
	//sun colors
	const float point = (-sun_dir.y + 1.0f) / 2.0f;
	Ogre::Vector3 sunCol = mSunGradient.getColor(point);
	sun_light->setSpecularColour(sunCol.x, sunCol.y, sunCol.z);
	Ogre::Vector3 ambientCol = mAmbientGradient.getColor(point);
	sun_light->setDiffuseColour(ambientCol.x, ambientCol.y, ambientCol.z);
	if (_hydrax && _hydrax->isVisible()) { //water colors
		_hydrax->setWaterColor(mWaterGradient.getColor(point));
		_hydrax->setSunPosition(sun_pos);
		_hydrax->setSunColor(sunCol);
	}
}

void EnvironmentServiceData::update(float elapsed_time)
{
	if (_skyx) {
		_update_environment_lighting();
		//_skyx->update(elapsed_time);
		_skyx->update(0);
	}
	if (_hydrax) {
		_hydrax_elapsed_time += elapsed_time;
		const float screen_occupation = World::instance()->visibility_service()->get_entity_screen_occupation(_hydrax_entity);
		if (screen_occupation > 0) {
			float t_max = 0.25f  * 0.020f / screen_occupation;
			t_max = Ogre::Math::Clamp(t_max, 0.020f, 0.100f);
			const float camera_yaw = _camera->getOrientation().getYaw().valueRadians();
			const float camera_pitch = _camera->getOrientation().getPitch().valueRadians();
			const bool camera_change = fabs(camera_yaw - _hydrax_last_camera_yaw) > 0.001f || fabs(camera_pitch - _hydrax_last_camera_pitch) > 0.001f;
			_hydrax_last_camera_yaw = camera_yaw;
			_hydrax_last_camera_pitch = camera_pitch;
			if (!_hydrax_enable || //first transition from disable to enable
				camera_change || //camera orientation change
				_hydrax_elapsed_time > t_max) {  //it's time to do a small update
				_hydrax->update(_hydrax_elapsed_time);
				_hydrax_elapsed_time = 0.0f;
				if (!_hydrax_enable) {
					for (int i = 0; i < 6; i++) {
						Ogre::TexturePtr txt = _hydrax->getRttManager()->getTexture((Hydrax::RttManager::RttType)i);
						if (!txt.isNull()) {
							Ogre::RenderTexture *rtt = txt->getBuffer()->getRenderTarget();					
							rtt->setActive(true);
						}
					}
					_hydrax_enable = true;
					qDebug() << "[EnvironmentServiceData::update] enable water with " + qNum(screen_occupation);
				}
			}
		}
		else if (_hydrax_enable) {
			_hydrax_enable = false;
			for (int i = 0; i < 6; i++) {
				Ogre::TexturePtr txt = _hydrax->getRttManager()->getTexture((Hydrax::RttManager::RttType)i);
				if (!txt.isNull()) {
					Ogre::RenderTexture *rtt = txt->getBuffer()->getRenderTarget();
					rtt->setActive(false);
				}
			}
			qDebug() << "[EnvironmentServiceData::update] disable water";
		}
	}
}

void EnvironmentServiceData::create(KeyValueList *sky_params, KeyValueList *terrain_params, KeyValueList *water_params)
{
	//create sky environment
	if (sky_params) { 
		if (sky_params->value("module") == "SkyX") {
			_skyx = new SkyX::SkyX(_scene_manager, _camera);
#if 1
			// No smooth fading
			_skyx->getMeshManager()->setSkydomeFadingParameters(false);
			// A little change to default atmosphere settings :)
			SkyX::AtmosphereManager::Options atmosphere_options = _skyx->getAtmosphereManager()->getOptions();
			//atmosphere_options.RayleighMultiplier = 0.003075f;
			atmosphere_options.RayleighMultiplier = 0.0015f;
			atmosphere_options.MieMultiplier = 0.00125f;
			atmosphere_options.InnerRadius = 9.92f;
			atmosphere_options.OuterRadius = 10.3311f;
			const int suntime = ArchiveManager::instance()->date_to_ms(sky_params->value("suntime"));
			const int sunrise = ArchiveManager::instance()->date_to_ms(sky_params->value("sunrise"));
			const int sunset = ArchiveManager::instance()->date_to_ms(sky_params->value("sunset"));			
			const float ms_to_hour = 1.0f / (1000 * 60 * 60);
			atmosphere_options.Time = Ogre::Vector3(
				suntime == -1 ? 7 : suntime * ms_to_hour,
				sunrise == -1 ? 6 : sunrise * ms_to_hour,
				sunset == -1 ? 18 : sunset * ms_to_hour);
			const float east_angle = Ogre::Degree(sky_params->value("east", "0").toInt()).valueRadians();
			atmosphere_options.EastPosition = Ogre::Vector2(cos(east_angle), -sin(east_angle));
			_skyx->getAtmosphereManager()->setOptions(atmosphere_options);
#endif
			// Create the sky
			_skyx->create();
			// Add a basic cloud layer
			_skyx->getCloudsManager()->add(SkyX::CloudLayer::Options(
				/*
				1000, //height
				0.0001f, //scale
				Ogre::Vector2(1,1), //wind direction
				0.125f*/
				)); //time multiplier
			//disable night settings
			_skyx->getMoonManager()->getMoonBillboard()->setVisible(false);
			_skyx->setStarfieldEnabled(false);
		}
		else
			qWarning() << "[EnvironmentServiceData::create] not supported sky module " + sky_params->value("module", "NO MODULE");
	}
	//create water plane
	if (water_params) {
		if (water_params->value("module") == "HydraX") {
			// Create Hydrax object
			_hydrax = new Hydrax::Hydrax(_scene_manager, _camera, _viewport);
			_camera->setFarClipDistance(5000);
			// Create our projected grid module  
			Hydrax::Module::ProjectedGrid *module 
				= new Hydrax::Module::ProjectedGrid(// Hydrax parent pointer
				_hydrax,
				// Noise module
				new Hydrax::Noise::Perlin(/*Generic one*/),
				// Base plane
				Ogre::Plane(Ogre::Vector3::UNIT_Y, 0.0f),
				// Normal mode
				Hydrax::MaterialManager::NM_VERTEX,
				// Projected grid options
				Hydrax::Module::ProjectedGrid::Options(/*Generic one*/));
			// Set our module
			_hydrax->setModule(static_cast<Hydrax::Module::Module*>(module));
			// Load all parameters from config file
			// Remarks: The config file must be in Hydrax resource group.
			// All parameters can be set/updated directly by code(Like previous versions),
			// but due to the high number of customizable parameters, since 0.4 version, Hydrax allows save/load config files.
			_hydrax->loadCfg(water_params->value("config").toStdString());
			//override some parameters
			_hydrax_altitude = water_params->value("altitude", "0").toFloat();
			_hydrax->setPosition(Ogre::Vector3(0, _hydrax_altitude, 0));			
			// Create water
			_hydrax->create();	
			// Add the Hydrax Rtt listener
			_hydrax->getRttManager()->addRttListener(this);			
			//create the water plane mesh
			Ogre::Plane water_plane = Ogre::Plane(Ogre::Vector3::UNIT_Y, _hydrax_altitude);
			Ogre::MeshManager::getSingleton().createPlane("water_plane", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
				water_plane, 10000, 10000, 20, 20, true, 1, 20, 20, Ogre::Vector3::UNIT_Z);
			_hydrax_entity = World::instance()->_get_scene_manager()->createEntity("water_entity", "water_plane");
			_hydrax_entity->setMaterialName("water_ground_hide");			
			World::instance()->_get_scene_manager()->getRootSceneNode()->attachObject(_hydrax_entity);			
			//track hydrax visibility
			World::instance()->visibility_service()->track_entity(_hydrax_entity);
			ZoneManager::instance()->add_entity("zone_water", _hydrax_entity);
			//set water ground
			//World::instance()->ground_service()->create_ground_entity("water_ground", "main", _hydrax_entity);
			World::instance()->ground_service()->set_min_altitude(_hydrax_altitude);
		}
		else if (water_params->value("module") == "cymo_water") {
			_water = new Water;
			const float altitude = water_params->value("altitude", "0").toFloat();
			_water->set_altitude(altitude);
			World::instance()->ground_service()->set_min_altitude(altitude);
			_water->create();
		}
		else
			qWarning() << "[EnvironmentServiceData::create] not supported water module " + water_params->value("module", "NO MODULE");
	}
	//create terrain
	if (terrain_params) {		
		if (terrain_params->value("module") == "TSM" && _scene_manager->getTypeName() == "TerrainSceneManager") {
			_tsm = static_cast<Ogre::TerrainSceneManager *>(_scene_manager);
			_tsm->setWorldGeometry(terrain_params->value("config").toStdString());
			if (_hydrax) {// Add the Hydrax depth technique to island material
				Ogre::MaterialPtr mat = static_cast<Ogre::MaterialPtr>(Ogre::MaterialManager::getSingleton().getByName(terrain_params->value("material").toStdString()));
				_hydrax->getMaterialManager()->addDepthTechnique(mat->createTechnique());
			}
			//register ground
			World::instance()->ground_service()->add_ground(this);
		}
		else
			qWarning() << "[EnvironmentServiceData::create] not supported terrain module " + terrain_params->value("module", "NO MODULE");
	}
}

void EnvironmentServiceData::preRenderTargetUpdate(const Hydrax::RttManager::RttType& Rtt)
{
	World::instance()->_hide_overlays();
	if (_hydrax_entity)
		_hydrax_entity->setVisible(false);

	// If needed in any case...
	bool underwater = _hydrax->_isCurrentFrameUnderwater();

	switch (Rtt)
	{
	case Hydrax::RttManager::RTT_REFLECTION:
		{
			// No stars in the reflection map
			//if (_skyx)
				//_skyx->setStarfieldEnabled(false);
		}
		break;

	case Hydrax::RttManager::RTT_REFRACTION:
		{
		}
		break;

	case Hydrax::RttManager::RTT_DEPTH: 
	case Hydrax::RttManager::RTT_DEPTH_REFLECTION:
		{
			// Hide SkyX components in depth maps
			if (_skyx) {
				_skyx->getMeshManager()->getEntity()->setVisible(false);
				//_skyx->getMoonManager()->getMoonBillboard()->setVisible(false);
			}
		}
		break;
	}
}

void EnvironmentServiceData::postRenderTargetUpdate(const Hydrax::RttManager::RttType& Rtt)
{
	World::instance()->_show_overlays();
	if (_hydrax_entity)
		_hydrax_entity->setVisible(true);

	bool underwater = _hydrax->_isCurrentFrameUnderwater();

	switch (Rtt)
	{
	case Hydrax::RttManager::RTT_REFLECTION:
		{
			//if (_skyx)
				//_skyx->setStarfieldEnabled(true);
			_hydrax->getMesh()->getSceneNode()->setVisible(true);
		}
		break;

	case Hydrax::RttManager::RTT_REFRACTION:
		{
		}
		break;

	case Hydrax::RttManager::RTT_DEPTH: 
	case Hydrax::RttManager::RTT_DEPTH_REFLECTION:
		{
			if (_skyx) {
				_skyx->getMeshManager()->getEntity()->setVisible(true);
				//_skyx->getMoonManager()->getMoonBillboard()->setVisible(true);
			}
		}
		break;
	}
}

void EnvironmentServiceData::set_visibility(bool sky, bool terrain, bool water)
{
	if (_skyx) {
		_skyx->getMeshManager()->getEntity()->setVisible(sky);
		//_skyx->getMoonManager()->getMoonBillboard()->setVisible(sky);
		//_skyx->setStarfieldEnabled(sky);
	}		
	if (_hydrax)
		_hydrax->getMesh()->getSceneNode()->setVisible(water);
	if (_water)
		_water->set_visibility(water);
	if (_tsm) {
#if 0
		Ogre::uint8 qid = _scene_manager->getWorldGeometryRenderQueue();		
		if (!terrain) {
			_scene_manager->setSpecialCaseRenderQueueMode(Ogre::SceneManager::SCRQM_EXCLUDE);
			_scene_manager->addSpecialCaseRenderQueue(qid);
		}
		else
			_scene_manager->removeSpecialCaseRenderQueue(qid);
#else
		_tsm->getTerrainRootNode()->setVisible(terrain);
#endif
	}
}

bool EnvironmentServiceData::is_on_ground(Ogre::Vector3 point)
{
	return _tsm != NULL || _hydrax != NULL;
}

float EnvironmentServiceData::get_height(Ogre::Vector3 point)
{
	float height = -FLT_MAX;
	if (_tsm) {
		const float terrain_height = _tsm->getHeightAt(point.x, point.z);
		height = __max(height, terrain_height);
	}
	if (_hydrax)
		height = __max(height, _hydrax_altitude);
	if (height != -FLT_MAX)
		return height;
	return point.y;
}

//EnvironmentService

EnvironmentService::EnvironmentService(const QString &name) : Service(name),
_d(NULL),
_initialised(false),
_started(false),
_ambient_light(Ogre::ColourValue::Black),
_background_color(Ogre::ColourValue::Black),
_visibility_mask(ET_ALL)
{
	_wrapper = new EnvironmentServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

EnvironmentService::~EnvironmentService()
{
	_clear();
	delete _wrapper;
	if (_d)
		delete _d;
}

QStringList EnvironmentService::accepted_events()
{
	return QStringList();
}

void EnvironmentService::event(Event *event)
{
	return;
}

void EnvironmentService::get_statistics(KeyValueList &stats)
{
	//TODO
}

bool EnvironmentService::initialise(const KeyValueList &params)
{
	if (_started)
		return false;	
	_create_sky = false;
	_create_terrain = false;
	_create_water = false;
	_initialised = true;
	return _initialised;
}

bool EnvironmentService::is_started() const
{
	return _started;
}

EnvironmentServiceInterface *EnvironmentService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void EnvironmentService::start()
{
	if (!_initialised || _started)
		return;		
	_started = true;
}

void EnvironmentService::stop()
{
	if (!_initialised || !_started)
		return;	
	if (_d)
		delete _d;
	_started = false;
}

void EnvironmentService::pre_update(float elapsed_time)
{
	if (!_started)
		return;
	if (!_d && (_create_sky || _create_terrain || _create_water)) { //first call to update, create environment
		Ogre::SceneManager *scene_manager = World::instance()->_get_scene_manager();
		Ogre::Camera *camera = World::instance()->_get_camera();
		//environment
		_d = new EnvironmentServiceData(scene_manager, camera, World::instance()->_get_main_viewport());
		_d->create(
			_create_sky ? &_sky_params : NULL, 
			_create_terrain ? &_terrain_params : NULL, 
			_create_water ? &_water_params : NULL);
		//ambient light
		scene_manager->setAmbientLight(_ambient_light);
		//background color
		World::instance()->_get_main_viewport()->setBackgroundColour(_background_color);
	}
	if (_d)
		_d->update(elapsed_time);
}

void EnvironmentService::update(float elapsed_time)
{
}

void EnvironmentService::_clear()
{
	stop();
}	

void EnvironmentService::create_sky(KeyValueList params)
{
	if (_create_sky)
		return;
	_create_sky = true;
	_sky_params = params;
}

void EnvironmentService::create_terrain(KeyValueList params)
{
	if (_create_terrain)
		return;
	_create_terrain = true;
	_terrain_params = params;
}

void EnvironmentService::create_water(KeyValueList params)
{
	if (_create_water)
		return;
	_create_water = true;
	_water_params = params;
}

void EnvironmentService::set_ambient_light(Ogre::ColourValue color)
{
	_ambient_light = color;
}

void EnvironmentService::set_background_color(Ogre::ColourValue color)
{
	_background_color = color;
}


int EnvironmentService::get_visibility()
{
	return _visibility_mask;
}

int EnvironmentService::set_visibility(int visibility_mask)
{
	if (!_d || visibility_mask == _visibility_mask)
		return _visibility_mask;
	const int old_visibility_mask = _visibility_mask;
	_visibility_mask = visibility_mask;
	_d->set_visibility(_visibility_mask & ET_SKY, _visibility_mask & ET_TERRAIN, _visibility_mask & ET_WATER);
	return old_visibility_mask;
}