//Gilles Cadet (April 2010)

#ifndef CYMO_MESH_ICON_H
#define CYMO_MESH_ICON_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
//OGRE_BEGIN

#include "cymo_precompiler.h"

#include "cymo_icon.h"

#include <QObject>
#include <QSet>

namespace CYMO
{

	//MeshIcon
	class MeshIcon : public Icon
	{
	protected:
		MeshIcon(const QString &name, const QString &mesh_name,	bool indicator);
		virtual ~MeshIcon();
	
	protected:		
		Ogre::SceneNode *_get_icon_node();

	private:
		const QString _mesh_name;

		friend class IconManager;

	};

}

#endif //CYMO_MESH_ICON_H