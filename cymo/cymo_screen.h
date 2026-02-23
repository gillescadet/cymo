//Gilles Cadet (October 2009)

#ifndef CYMO_SCREEN_H
#define CYMO_SCREEN_H

#include "cymo_precompiler.h"

#include "cymo_key_value_list.h"

#include <QObject>
#include <QSize>
#include <QHash>
#include <QSet>

namespace Ogre
{
	class Entity;
	class SceneNode;
}

namespace CYMO
{

	class OgreDynamicTexture;
	class Screen;

	//Screen
	class ScreenListener
	{
	public:
		virtual void on_click(Screen *screen) {}
		virtual void on_mouse_exit(Screen *screen) {}
		virtual void on_mouse_over(Screen *screen) {}
	};

	//Screen
	class Screen : public QObject
	{

		Q_OBJECT	

	public:		
		Ogre::Entity *entity() { return _entity; }

	public:
		virtual void hide();		
		virtual void show();
		virtual void update(float delta_time) = 0;		

	public:
		void add_listener(ScreenListener *screen_listener);
		void remove_listener(ScreenListener *screen_listener);
		bool is_visible() const;
		const QString &name() const { return _name; }			
		void set_custom_material(const QString &custom_material);
		void set_property(const QString &property, const QString &value);

	protected:
		Screen(const QString &name, Ogre::Entity *entity, bool adjust_texture = false, const QString &custom_material = "");
		virtual ~Screen();

	protected: //overriden from QObject
		bool event(QEvent* event);	

	protected:		
		OgreDynamicTexture *select_texture(QSize size, bool need_transparency);
		KeyValueList _properties;

	private:
		OgreDynamicTexture *_add_texture(QSize size, bool need_transparency);

	private:
		const QString _name;
		Ogre::Entity *_entity;
		OgreDynamicTexture *_last_texture;
		bool _last_support_transparency;
		QHash<OgreDynamicTexture *, bool> _textures;		
		bool _adjust_texture;				
		QString _custom_material;
		QSet<ScreenListener *> _listeners;

		friend class ScreenItem;
		friend class ScreenService;
		friend class World;

	};

}

#endif //CYMO_SCREEN_H