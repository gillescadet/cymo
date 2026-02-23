//Gilles Cadet (October 2009)

#include "cymo_screen.h"

#include "cymo_ogre_dynamic_texture.h"
#include "cymo_ogre_entity_data.h"
#include "cymo_world.h"

#include <QEvent>
#include <QUuid>

#include "OgreEntity.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"

using namespace CYMO;

//Screen
Screen::Screen(const QString &name, Ogre::Entity* entity, bool adjust_texture, const QString &custom_material):
_name(name),
_entity(entity),
_last_texture(NULL),
_adjust_texture(adjust_texture),
_custom_material(custom_material)
{
}

Screen::~Screen()
{
	for (QHash<OgreDynamicTexture *, bool>::iterator it = _textures.begin(); it != _textures.end(); ++it) {
		Ogre::MaterialManager::getSingleton().remove(it.key()->texture_name().toStdString() + "_material");
		delete it.key();
	}
}

OgreDynamicTexture *Screen::_add_texture(QSize size, bool need_transparency)
{
	//Create texture
	const QString txt_name = QUuid::createUuid().toString();
	OgreDynamicTexture *texture = new OgreDynamicTexture(txt_name, size);
	_textures.insert(texture, need_transparency);
	//Create associated material
	Ogre::Pass *pass;
	Ogre::TextureUnitState *texUnit;
	if (_custom_material.isEmpty()) {
		Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create(txt_name.toStdString() + "_material", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		pass = material->getTechnique(0)->getPass(0);
		pass->setLightingEnabled(false);
		if (need_transparency) {
			pass->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
			pass->setDepthWriteEnabled(false);
		}
		else
			pass->setSceneBlending(Ogre::SBT_REPLACE);
		texUnit = pass->createTextureUnitState(txt_name.toStdString());
	}
	else {
		Ogre::MaterialPtr custom_material = Ogre::MaterialManager::getSingleton().getByName(_custom_material.toStdString(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		Ogre::MaterialPtr material = custom_material->clone(txt_name.toStdString() + "_material");
		pass = material->getTechnique(0)->getPass(0);
		if (need_transparency) {
			pass->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
			pass->setDepthWriteEnabled(false);
		}
		else
			pass->setSceneBlending(Ogre::SBT_REPLACE);
		texUnit = pass->getTextureUnitState("diffuse_map");
		texUnit->setTextureName(txt_name.toStdString());
	}
	if (_adjust_texture) {		
		QVector<Ogre::VertexElementSemantic> sems;
		sems.append(Ogre::VES_TEXTURE_COORDINATES);
		OgreEntityData *entity_data = World::instance()->_get_entity_data(_entity, &sems);
		Q_ASSERT_X(entity_data->tex_coords, "Screen::_add_texture", "no texture coordinates");		
		float min_u = 1.0f, max_u = 0.0f, min_v = 1.0f, max_v = 0.0f;
		for (int i = 0; i < entity_data->vertex_count; i++) { //get max of u and v
			const Ogre::Vector2 &t = entity_data->tex_coords[i];
			min_u = __min(min_u, t.x);
			max_u = __max(max_u, t.x);
			min_v = __min(min_v, t.y);
			max_v = __max(max_v, t.y);
		}
		const float screen_u = max_u - min_u, screen_v = max_v - min_v;
		World::instance()->_release_entity_data(entity_data);
		Q_ASSERT_X(screen_u > 0 && screen_v > 0, "Screen::_add_texture", "null texture coordinates");
		const float screen_ratio = screen_u / screen_v;
		const float image_ratio = (float)size.width() / size.height();
		float image_u, image_v;
		if (image_ratio < 1) {
			image_u = image_ratio;
			image_v = 1;
		}
		else {
			image_u = 1;
			image_v = 1 / image_ratio;
		}
		float scale;
		if (screen_ratio < image_ratio)
			scale = screen_u / image_u;
		else
			scale = screen_v / image_v;		
		texUnit->setTextureScale(scale * image_u, scale * image_v);
		texUnit->setTextureScroll(-((min_u + max_u - 1) * 0.5 / (scale * image_u)), -((min_v + max_v - 1) * 0.5 / (scale * image_v)));
		texUnit->setTextureAddressingMode(Ogre::TextureUnitState::TAM_BORDER);
		texUnit->setTextureBorderColour(Ogre::ColourValue(0, 0, 0, need_transparency ? 0 : 1));
	}
#if 0 //not usefull until mipmapping is enabled
	texUnit->setTextureFiltering(Ogre::TFO_ANISOTROPIC);
	texUnit->setTextureAnisotropy(8);
#endif
	return texture;
}

OgreDynamicTexture *Screen::select_texture(QSize size, bool need_transparency)
{
	if (_last_texture && _last_texture->size() == size && _last_support_transparency == need_transparency) //check last texture size and transparency compatibility
		return _last_texture;
	//find the good size one
	OgreDynamicTexture *texture = NULL;
	for (QHash<OgreDynamicTexture *, bool>::iterator it = _textures.begin(); it != _textures.end(); ++it) { //find the compatible one
		if (it.key()->size() == size && it.value() == need_transparency) {
			texture = it.key();
			break;
		}
	}
	if (!texture) //create it if not exist
		texture = _add_texture(size, need_transparency);
	//change material
	_entity->setMaterialName(texture->texture_name().toStdString() + "_material");
	_last_texture = texture;
	_last_support_transparency = need_transparency;
	return texture;
}

void Screen::set_property(const QString &property, const QString &value)
{
	_properties[property] = value;
}

bool Screen::is_visible() const
{
	return _entity->getParentSceneNode() && _entity->isVisible();
}

void Screen::hide()
{
	_entity->setVisible(false);
}

void Screen::show()
{
	_entity->setVisible(true);
}

void Screen::add_listener(ScreenListener *screen_listener)
{
	_listeners.insert(screen_listener);
}

void Screen::remove_listener(ScreenListener *screen_listener)
{
	_listeners.remove(screen_listener);
}

bool Screen::event(QEvent* event)
{
	switch (event->type()) {
		case QEvent::Leave:
			{
				for (QSet<ScreenListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
					(*it)->on_mouse_exit(this);
				break;
			}
		case QEvent::Enter:
			{
				for (QSet<ScreenListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
					(*it)->on_mouse_over(this);
				break;
			}
		case QEvent::MouseButtonPress:
		case QEvent::MouseButtonDblClick:
			{
				for (QSet<ScreenListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) //call listeners
					(*it)->on_click(this);
				break;
			}
	}
	event->accept();
	return QObject::event(event);
}

void Screen::set_custom_material(const QString &custom_material)
{
	_custom_material = custom_material;
}