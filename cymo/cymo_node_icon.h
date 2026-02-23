//Gilles Cadet (April 2010)

#ifndef CYMO_NODE_ICON_H
#define CYMO_NODE_ICON_H

#include "cymo_precompiler.h"

#include "cymo_icon.h"

namespace CYMO
{

	//NodeIcon
	class NodeIcon : public Icon
	{
	public: //overriden from Icon		
		virtual void update(float delta_time);

	protected:
		NodeIcon(const QString &name, Ogre::SceneNode *node, bool indicator);
		virtual ~NodeIcon();
	
	protected:		
		Ogre::SceneNode *_get_icon_node();

	protected: //overriden from Icon
		bool event(QEvent* event);

	private:
		Ogre::SceneNode *_icon_node;

		friend class IconManager;

	};

}

#endif //CYMO_NODE_ICON_H