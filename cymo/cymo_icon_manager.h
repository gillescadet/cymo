//Gilles Cadet (March 2010)

#ifndef CYMO_ICON_MANAGER_H
#define CYMO_ICON_MANAGER_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
//OGRE_BEGIN

#include "cymo_precompiler.h"

#include "cymo_singleton.h"

namespace Ogre
{
	class SceneNode;
}

class QString;

#include <QHash>

namespace CYMO
{
	class Icon;

	//IconManager
	class IconManager : public Singleton<IconManager>
	{
	public:
		Icon *copy_icon(const QString &name);
		Icon *create_icon(const QString &name, const QString &type, bool indicator = false, Ogre::SceneNode *node = NULL);
		void destroy_icon(const QString &name);
		Icon *get_icon(const QString &name);		

	private:
		IconManager();
		virtual ~IconManager();

	private:
		QHash<QString, Icon *> _icons;

		friend class Singleton<IconManager>;
	};

}

#endif //CYMO_ICON_FACTORY_H