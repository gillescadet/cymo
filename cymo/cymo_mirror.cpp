//Gilles Cadet (February 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgreRenderTarget.h"
#include "OgreRenderTargetListener.h"
#include "OgreRenderTexture.h"
#include "OgreSceneManager.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
#include "OgreTextureManager.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_mirror.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_world.h"

//#define DEBUG_CYMO_MIRROR

#include <QHash>

using namespace CYMO;

//Mirror

Mirror::Mirror(const QString &name, QSize texture_size) :
_camera(NULL),
_name(name),
_texture_name(name),
_texture_size(texture_size),
_rtt(NULL),
_active(false)
{
}

Mirror::~Mirror()
{
	_destroy();
}

void Mirror::activate(bool active, Ogre::Camera *camera)
{
	if (_active == active)
		return;
	if (_camera != camera)
		_destroy();
	_camera = camera;
	if (active && !_rtt)
		_create();
#if 1
	_rtt->setActive(active);
#else
	_rtt->setActive(false);
#endif
	_active = active;
}

void Mirror::_destroy()
{
	//destroy the render texture
	if (_rtt) {
		_rtt->removeAllListeners();
		_rtt->removeAllViewports();
	}
	Ogre::TextureManager::getSingleton().remove(_texture_name.toStdString());
	_active = false;
}

void Mirror::_create()
{
#ifdef DEBUG_CYMO_MIRROR
	if (fabsf(_plane.normal.y) < 0.99f)
		Ogre::MeshManager::getSingleton().createPlane(_name.toStdString() + "_plane_mesh", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, _plane, 100, 100,
		1, 1, true, 1, 1, 1, Ogre::Vector3::UNIT_Y);
	else
		Ogre::MeshManager::getSingleton().createPlane(_name.toStdString() + "_plane_mesh", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, _plane, 100, 100, 
		1, 1, true, 1, 1, 1, Ogre::Vector3::UNIT_Z);
	Ogre::Entity* plane_entity = World::instance()->_get_scene_manager()->createEntity(_name.toStdString() + "_plane_entity", _name.toStdString() + "_plane_mesh");
	Ogre::SceneNode *node = World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();
	node->attachObject(plane_entity);
	node->showBoundingBox(true);
#endif
	//create the render texture
	Ogre::TexturePtr tex = Ogre::TextureManager::getSingleton().createManual(_texture_name.toStdString(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, 
		Ogre::TEX_TYPE_2D, _texture_size.width(), _texture_size.height(), 0, Ogre::PF_R8G8B8, Ogre::TU_RENDERTARGET);
	_rtt = tex->getBuffer()->getRenderTarget();
	_rtt->addViewport(_camera)->setOverlaysEnabled(false);
	_rtt->addListener(this);
	_rtt->setActive(false);
	//add a texture unit reflection to all appropried materials
	QHash<QString, bool> material_done;
	for (int i = 0; i < _mirror_entities.size(); i++) { 
		MirrorEntity &me = _mirror_entities[i];
		Ogre::Entity *entity = me.entity;
		for (int j = 0; j < entity->getNumSubEntities(); j++) { //loop over sub entities
			Ogre::MaterialPtr mat = entity->getSubEntity(j)->getMaterial();
			QString material_name = QString::fromStdString(mat->getName());
			if (material_done.contains(material_name)) { //skip already done material
				me.mirrored = material_done.value(material_name);
				continue;			
			}			
			QSet<Ogre::SubEntity *> filter_sub_entities;
			Ogre::Material::TechniqueIterator ti = mat->getTechniqueIterator();
			while (ti.hasMoreElements()) { //loop over techniques
				Ogre::Technique* technique = ti.getNext();
				Ogre::Technique::PassIterator pi = technique->getPassIterator();
				while (pi.hasMoreElements()) { //loop over passes
					Ogre::Pass *pass = pi.getNext();
					Ogre::Pass::TextureUnitStateIterator tui = pass->getTextureUnitStateIterator();
					while (tui.hasMoreElements()) { //loop over texture units
						Ogre::TextureUnitState *texture_unit = tui.getNext();						
						if (texture_unit->getName() == "reflection_map") { //check texture unit name
							texture_unit->setTextureName(_texture_name.toStdString());
							texture_unit->setTextureAddressingMode(Ogre::TextureUnitState::TAM_CLAMP);
							me.mirrored = true;							
							filter_sub_entities.insert(entity->getSubEntity(j));							
						}
					}
				}
			}
			material_done.insert(material_name, me.mirrored);
			//track this entity
			if (me.mirrored)
				World::instance()->visibility_service()->track_entity(entity, filter_sub_entities);
		}
	}
}

void Mirror::preRenderTargetUpdate(const Ogre::RenderTargetEvent& evt)
{
	for (int i = 0; i < _mirror_entities.size(); i++) { //hide some entities
		MirrorEntity &me = _mirror_entities[i];
		me.visible = me.entity->getVisible();
		me.entity->setVisible(false);
	}
	_camera->enableReflection(_plane);
	Ogre::Plane plane_offset = _plane;
	plane_offset.d -= 0.01f; 
	_camera->enableCustomNearClipPlane(plane_offset);
}

void Mirror::postRenderTargetUpdate(const Ogre::RenderTargetEvent& evt)
{
	for (int i = 0; i < _mirror_entities.size(); i++) { //unhide some entities
		MirrorEntity &me = _mirror_entities[i];
		me.entity->setVisible(me.visible);
	}
	_camera->disableReflection();
	_camera->disableCustomNearClipPlane();
}

void Mirror::add_mirror_entity(Ogre::Entity *entity)
{
	_mirror_entities.append(MirrorEntity(entity));
}

bool Mirror::is_visible(const Ogre::Camera &camera) const
{
	if (!_rtt)
		return true; //early true
	if (_plane.getSide(camera.getRealPosition()) != Ogre::Plane::POSITIVE_SIDE) //early false: bad eye side
		return false;	
#if 1
	VisibilityServiceInterface *visibility_service = World::instance()->visibility_service();
	for (int i = 0; i < _mirror_entities.size(); i++) { //early true: one entity has visible pixels
		const MirrorEntity &me = _mirror_entities[i];
		if (me.mirrored && visibility_service->get_entity_pixel_count(me.entity))
			return true;
	}
	return false; //slowly false: none visible entities
#elif 1
	for (int i = 0; i < _mirror_entities.size(); i++) { //early true: one entity is in the frustum
		const MirrorEntity &me = _mirror_entities[i];
		if (me.mirrored && camera.isVisible(me.entity->getWorldBoundingBox()))
			return true;
	}
	return false; //slowly false: all entities are out of the frustum
#else
	return true; //early true
#endif
}