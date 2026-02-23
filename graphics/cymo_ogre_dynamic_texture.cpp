//Gilles Cadet (August 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreHardwarePixelBuffer.h"
#include "OgreTextureManager.h"
//OGRE_END

#include "cymo_ogre_dynamic_texture.h"

using namespace CYMO;

OgreDynamicTexture::OgreDynamicTexture(const QString &tex_name, QSize size) :
_tex_name(tex_name),
_size(size)
{
	//Create texture and fill blank
	_texture = Ogre::TextureManager::getSingleton().createManual(
		_tex_name.toStdString(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
		Ogre::TEX_TYPE_2D, _size.width(), _size.height(), 0, Ogre::PF_BYTE_RGBA,
		Ogre::TU_DYNAMIC_WRITE_ONLY_DISCARDABLE);
	Ogre::HardwarePixelBufferSharedPtr pixelBuffer = _texture->getBuffer();
	pixelBuffer->lock(Ogre::HardwareBuffer::HBL_DISCARD);	
	const Ogre::PixelBox& pixelBox = pixelBuffer->getCurrentLock();
	_tex_size = QSize(pixelBox.rowPitch, _size.height());
	size_t dstBpp = Ogre::PixelUtil::getNumElemBytes(pixelBox.format);
	size_t dstPitch = pixelBox.rowPitch * dstBpp;
	//Q_ASSERT_X(pixelBox.rowPitch == _size.width(), "OgreDynamicTexture::OgreDynamicTexture", "invalid texture size");
	Ogre::uint8* dstData = static_cast<Ogre::uint8*>(pixelBox.data);
	memset(dstData, 255, dstPitch * _size.height());
	pixelBuffer->unlock();
}

OgreDynamicTexture::~OgreDynamicTexture()
{
	_texture.setNull();
}

//Gilles Cadet (October 2009)
//TODO: use region to optimize texture updates. Need to change texture type or 
//use a subtexture Ogre API access.

void OgreDynamicTexture::update(unsigned char *image_bits, const QRegion *region)
{
	Q_ASSERT_X(!region, "OgreDynamicTexture::update", "not supported");
	//Lock the texture buffer
	Ogre::HardwarePixelBufferSharedPtr pixelBuffer = _texture->getBuffer();
	pixelBuffer->lock(Ogre::HardwareBuffer::HBL_DISCARD);
	const Ogre::PixelBox& pixelBox = pixelBuffer->getCurrentLock();
	size_t dstBpp = Ogre::PixelUtil::getNumElemBytes(pixelBox.format);
	size_t dstPitch = pixelBox.rowPitch * dstBpp;
	Ogre::uint8* dstData = static_cast<Ogre::uint8*>(pixelBox.data);
	//Copy data
	const int image_pitch = _size.width() * 4;
	if (dstPitch == image_pitch)
		memcpy(dstData, image_bits, dstPitch * _size.height());
	else {		
		for (int i = 0; i < _size.height(); i++) {
			memcpy(dstData, image_bits, image_pitch);
			dstData += dstPitch;
			image_bits += image_pitch;
		}
	}
	//Unlock the texture buffer
	pixelBuffer->unlock();
}