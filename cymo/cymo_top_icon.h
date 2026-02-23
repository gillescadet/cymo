//Gilles Cadet (April 2010)

#ifndef CYMO_TOP_ICON_H
#define CYMO_TOP_ICON_H

#include "cymo_precompiler.h"

#include "cymo_node_icon.h"

namespace CYMO
{

	//TopIcon
	class TopIcon : public NodeIcon
	{
	public: //overriden from Icon		
		void update(float delta_time);

	public:
		void set_animation(const QString &animation);

	protected:
		TopIcon(const QString &name, Ogre::SceneNode *node, bool indicator);
		virtual ~TopIcon();

	protected: //overriden from Icon
		bool event(QEvent* event);

	protected: //overriden from Icon
		void _init_state();
		void _on_set_state(int state);

	private:
		Ogre::AnimationState *_anim;
		QString _animation_name;
		Ogre::Entity *_animable_entity;

		friend class IconManager;
	};

}

#endif //CYMO_TOP_ICON_H