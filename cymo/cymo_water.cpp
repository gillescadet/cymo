//Gilles Cadet (February 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreMeshManager.h"
#include "OgreRenderTarget.h"
#include "OgreRenderTargetListener.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreTextureManager.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_water.h"

#include "cymo_mirror.h"
#include "cymo_mirror_service_interface.h"
#include "cymo_world.h"

using namespace CYMO;

//Water

Water::Water() :
_altitude(0.0f),
_water_entity(NULL),
_mirror(NULL)
{
}

Water::~Water()
{
	if (_mirror) {
		World *world = World::instance();
		world->mirror_service()->destroy_mirror("water_reflection");
		Ogre::SceneManager *scene_manager = world->_get_scene_manager();
		if (_water_entity)
			scene_manager->getRootSceneNode()->detachObject(_water_entity);
		scene_manager->destroyEntity("water_entity");
	}
}

bool Water::create()
{
	World *world = World::instance();
	Ogre::SceneManager *scene_manager = world->_get_scene_manager();
	Ogre::Camera *camera = world->_get_camera();
	_mirror = world->mirror_service()->create_mirror("water_reflection", QSize(512, 512));
	//create the water plane mesh
	Ogre::Plane water_plane = Ogre::Plane(Ogre::Vector3::UNIT_Y, _altitude);
	Ogre::MeshManager::getSingleton().createPlane("water_plane", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
		water_plane, 10000, 10000, 20, 20, true, 1, 20, 20, Ogre::Vector3::UNIT_Z);
	//create a water entity using the mesh, give it the shader material, and attach it to a scene node origin
	_water_entity = scene_manager->createEntity("water_entity", "water_plane");
	_water_entity->setMaterialName("water");
	scene_manager->getRootSceneNode()->attachObject(_water_entity);
	//active mirror
	_mirror->add_mirror_entity(_water_entity);
	_mirror->set_plane(water_plane);
	_mirror->activate(true, camera);
	return true;
}

void Water::set_visibility(bool visible)
{
	if (_water_entity)
		_water_entity->setVisible(visible);
}