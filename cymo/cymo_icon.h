//Gilles Cadet (March 2010)

#ifndef CYMO_ICON_H
#define CYMO_ICON_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreAxisAlignedBox.h"
#include "OgreVector3.h"
//OGRE_BEGIN

#include "cymo_precompiler.h"

#include <QObject>
#include <QSet>
#include <QVector>

namespace Ogre
{
	class Entity;
	class SceneNode;
}

namespace CYMO
{

	class Icon;
	class TitleScreen;
	
	//IconListener
	class IconListener
	{
	public:
		virtual void on_click(Icon *icon) {}
		virtual void on_mouse_exit(Icon *icon) {}
		virtual void on_mouse_over	(Icon *icon) {}
	};

	//Icon
	class Icon : public QObject
	{

		Q_OBJECT

	public:
		//Ogre::Entity *entity() { return _entity; }

	public:
		void attach_to(Ogre::SceneNode *parent_node, Ogre::Vector3 node_offset = Ogre::Vector3::ZERO, bool overlay = false);
		void active_rotation(bool active) { _active_rotation = active; }
		void add_listener(IconListener *icon_listener);		
		void hide();		
		Ogre::SceneNode *get_attached_node() { return _parent_node; }
		Ogre::Entity *get_main_entity() { return _main_entity; }
		float get_max_scale() const { return _max_scale; }
		float get_scale() const { return _scaling_factor; }
		Ogre::Vector3 get_size(bool scaled);
		int get_state() const { return _state; }		
		void hide_title();
		const QString &icon_name() const { return _name; }
		bool is_auto_updated() const { return _auto_update; }
		bool is_checked() { return _checked; }
		bool is_visible() const;
		void show();
		void remove_listener(IconListener *icon_listener);		
		void set_auto_update(bool auto_update, int normal_scale_state = 0, int max_scale_state = 1);
		void set_checked(bool checked) { _checked = checked; }				
		void set_height(float height);				
		void set_max_scale(float max_scale);		
		void set_state(int state);		
		void set_title(const QString &title, const Ogre::Vector3 &offset = Ogre::Vector3::ZERO, float scale = 1.0f, bool top = true);
		void scale(float scaling_factor = 1.0f);
		void show_title();
		virtual void update(float delta_time);
		
	protected:
		Icon(const QString &name, bool indicator);
		virtual ~Icon();

	protected:		
		virtual Ogre::SceneNode *_get_icon_node() = 0;
		virtual void _init_state() {}
		virtual void _on_set_state(int state) { _state = state; }		
	
	protected: //overriden from QObject
		virtual bool event(QEvent* event);	

	protected:
		void _reset();

	protected:
		const float _rotation_speed;
		const float _translation_speed;
		QVector<Ogre::Entity *> _entities;
		Ogre::SceneNode *_node;	
		Ogre::SceneNode *_title_node;	
		bool _active_rotation;
		
	private:
		bool _check_entities();		
		void _create_title_node();

	private:
		const QString _name;		
		QSet<IconListener *> _listeners;		
		Ogre::Vector3 _node_offset;
		Ogre::SceneNode *_parent_node;		
		float _height;
		bool _indicator;
		int _state;
		Ogre::Vector3 _scale;	
		bool _overlay;
		Ogre::AxisAlignedBox _box;
		float _scaling_factor;
		Ogre::Entity *_main_entity;
		TitleScreen *_title_screen;
		bool _title_top;
		float _title_scale;
		Ogre::Vector3 _title_offset;
		Ogre::AxisAlignedBox _title_box;
		bool _checked;
		float _scale_duration;
		float _target_scale;
		float _target_scale_time;
		bool _auto_update;
		int _normal_scale_state;
		int _max_scale_state;
		float _scale_speed;
		float _max_scale;

		friend class IconManager;
	};

}

#endif //CYMO_ICON_H