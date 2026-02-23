//Gilles Cadet (April 2010)

#ifndef CYMO_NODE_TEMPLATE_MANAGER_H
#define CYMO_NODE_TEMPLATE_MANAGER_H

#include "cymo_precompiler.h"

#include "cymo_singleton.h"

#include <QHash>

namespace Ogre
{
	class Entity;
	class SceneNode;
}

namespace CYMO
{

	//NodeTemplateManager
	class NodeTemplateManager : public Singleton<NodeTemplateManager>
	{
	public:
		Ogre::SceneNode *apply_template(const QString &name, const QString &suffix, Ogre::SceneNode *new_node = NULL);
		bool create_template(const QString &name, Ogre::SceneNode *node);
		void destroy_template(const QString &name);		

	public:		
		void copy_node(Ogre::SceneNode *node, Ogre::SceneNode *new_node, const QString &suffix) const;
		void destroy_node(Ogre::SceneNode *node) const;
		void fill_node_entities(Ogre::SceneNode *node, QVector<Ogre::Entity *> &entities) const;

	protected:
		NodeTemplateManager();
		virtual ~NodeTemplateManager();	

	private:
		QHash<QString, Ogre::SceneNode *> _templates;

		friend class Singleton<NodeTemplateManager>;
	};

}

#endif //CYMO_NODE_TEMPLATE_MANAGER_H