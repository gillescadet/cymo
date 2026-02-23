//Gilles Cadet (October 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreMaterialManager.h"
#include "OgrePass.h"
#include "OgreTechnique.h"
//OGRE_END

#include "cymo_ogre_overlay.h"

using namespace CYMO;

#include <QString>
#include <QUuid>

//OgreOverlay

OgreOverlay::OgreOverlay(const QString &name) : Ogre::ManualObject(name.toStdString())
{
	setRenderQueueGroup(Ogre::RENDER_QUEUE_OVERLAY);
	setUseIdentityProjection(true);
	setUseIdentityView(true);
	setQueryFlags(0);
}
	
OgreOverlay::~OgreOverlay()
{
}

void OgreOverlay::draw_line(const Ogre::Vector3 &p1, const Ogre::Vector3 &p2)
{
	begin("", Ogre::RenderOperation::OT_LINE_LIST);
	position(p1);
	position(p2);
	end();
}

void OgreOverlay::draw_rect(const Ogre::AxisAlignedBox &box, bool filled)
{
	if (filled) {
		begin("", Ogre::RenderOperation::OT_TRIANGLE_FAN);
		position(box.getMinimum().x, box.getMaximum().y, -1);
		position(box.getMaximum().x, box.getMaximum().y, -1);
		position(box.getMaximum().x, box.getMinimum().y, -1);
		position(box.getMinimum().x, box.getMinimum().y, -1);
		end();
	}
	else {
		begin("", Ogre::RenderOperation::OT_LINE_STRIP);
		position(box.getMinimum().x, box.getMaximum().y, -1);
		position(box.getMaximum().x, box.getMaximum().y, -1);
		position(box.getMaximum().x, box.getMinimum().y, -1);
		position(box.getMinimum().x, box.getMinimum().y, -1);
		position(box.getMinimum().x, box.getMaximum().y, -1);
		end();
	}
}

void OgreOverlay::draw_texture(const Ogre::AxisAlignedBox &box, const QString &texture_name, bool transparent)
{
	const QString mat_name = QUuid::createUuid().toString();
	Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().create(mat_name.toStdString(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
	material->getTechnique(0)->getPass(0)->setLightingEnabled(false);
	material->getTechnique(0)->getPass(0)->createTextureUnitState(texture_name.toStdString());
	material->getTechnique(0)->getPass(0)->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
	material->getTechnique(0)->getPass(0)->setDepthWriteEnabled(false);
	begin(mat_name.toStdString(), Ogre::RenderOperation::OT_TRIANGLE_FAN);	
	position(box.getMinimum().x, box.getMinimum().y, -1);
	textureCoord(0, 1);
	position(box.getMaximum().x, box.getMinimum().y, -1);
	textureCoord(1, 1);
	position(box.getMaximum().x, box.getMaximum().y, -1);
	textureCoord(1, 0);
	position(box.getMinimum().x, box.getMaximum().y, -1);
	textureCoord(0, 0);
	end();
}

void OgreOverlay::draw_text(QPointF pos, const QString &text)
{
	
}