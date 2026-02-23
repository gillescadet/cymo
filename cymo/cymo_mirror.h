//Gilles Cadet (February 2010)

#ifndef CYMO_MIRROR_H
#define CYMO_MIRROR_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgrePlane.h"
#include "OgreRenderTargetListener.h"
//OGRE_END

#include "cymo_precompiler.h"

#include <QPair>
#include <QSize>
#include <QVector>

namespace CYMO
{
	//MirrorEntity
	struct MirrorEntity
	{
	public:
		MirrorEntity() {}
		MirrorEntity(Ogre::Entity *a_entity) : entity(a_entity), visible(false), mirrored(false) {}

	public:
		Ogre::Entity *entity;
		bool visible;
		bool mirrored;

	public:
		MirrorEntity& operator= (const MirrorEntity& other) 
		{ 
			entity = other.entity;
			visible = other.visible;
			mirrored = other.mirrored;
			return *this; 
		}
	};

	//Mirror
	class Mirror : public Ogre::RenderTargetListener
	{
	public: //overriden from Ogre::RenderTargetListener
		void preRenderTargetUpdate(const Ogre::RenderTargetEvent& evt);
        void postRenderTargetUpdate(const Ogre::RenderTargetEvent& evt);

	public:
		void add_mirror_entity(Ogre::Entity *entity);
		void activate(bool active, Ogre::Camera *camera = NULL);
		bool is_active() const { return _active; }		
		bool is_visible(const Ogre::Camera &camera) const;
		const QString &name() const { return _name; }
		const Ogre::Plane &plane() const { return _plane; }
		void set_plane(const Ogre::Plane &plane) { _plane = plane; }
		const QString &texture_name() const { return _texture_name; }
		QSize texture_size() const { return _texture_size; }

	private:
		Mirror(const QString &name, QSize texture_size);
		virtual ~Mirror();

	private:
		void _create();
		void _destroy();

	private:
		Ogre::Camera *_camera;
		Ogre::Plane _plane;
		Ogre::RenderTarget *_rtt;
		QString _name;
		QString _texture_name;
		QSize _texture_size;
		bool _active;
		QVector<MirrorEntity> _mirror_entities;

		friend class MirrorService;
	};

}

#endif //CYMO_MIRROR_H