//Gilles Cadet (August 2009)

#ifndef CYMO_OGRE_DYNAMIC_TEXTURE_H
#define CYMO_OGRE_DYNAMIC_TEXTURE_H

#include "cymo_graphics.h"

#include <QImage>
#include <QMutex>
#include <QRegion>
#include <QSize>
#include <QString>
#include <QTime>

#include "OgreTexture.h"

namespace CYMO
{

	//OgreDynamicTexture
	class CYMO_GRAPHICS_API OgreDynamicTexture
	{

	public:
		OgreDynamicTexture(const QString &tex_name, QSize size);
		virtual ~OgreDynamicTexture();

	public:		
		const QSize &size() const { return _size; }
		const QString &texture_name() const { return _tex_name; }
		const QSize &texture_size() const { return _tex_size; }
		void update(unsigned char *image_bits, const QRegion *region = NULL);

	private:		
		QString _tex_name;
		QSize _size;		
		QSize _tex_size;		
		Ogre::TexturePtr _texture;

	};

}

#endif //CYMO_OGRE_DYNAMIC_TEXTURE_H