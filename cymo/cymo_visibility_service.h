//Gilles Cadet (March 2010)

#ifndef CYMO_VISIBILITY_SERVICE_H
#define CYMO_VISIBILITY_SERVICE_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreMaterialManager.h"
#include "OgrePixelFormat.h"
#include "OgreRenderTargetListener.h"
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_visibility_service_interface.h"
#include "cymo_service.h"

#include <QHash>
#include <QSet>
#include <QSize>
#include <QVector>

namespace CYMO
{

	class VisibilityListener;
	class VisibilityServiceWrapper;
	
	//VisibilityService
	class VisibilityService : public Service, public VisibilityServiceInterface, public Ogre::RenderTargetListener, public Ogre::MaterialManager::Listener
	{
	public:
		static const int MAX_ENTITY_COUNT = 1 << 16;

	public: //overriden from Ogre::RenderTargetListener
		void preRenderTargetUpdate(const Ogre::RenderTargetEvent& evt);
        void postRenderTargetUpdate(const Ogre::RenderTargetEvent& evt);

	public: //overriden from Ogre::MaterialManager::Listener
		Ogre::Technique* handleSchemeNotFound(
			unsigned short schemeIndex, 
			const Ogre::String& schemeName, 
			Ogre::Material* originalMaterial, 
			unsigned short lodIndex, 
			const Ogre::Renderable* rend);

	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);		
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		VisibilityServiceInterface *service_interface();
		void start();		
		void stop();		
		void pre_update(float elapsed_time);
		void update(float elapsed_time);

	private:
		VisibilityService(const QString &name);
		virtual ~VisibilityService();

	private: //overriden from VisibilityServiceInterface			
		float get_buffer_error();
		int get_entity_pixel_count(Ogre::Entity *entity);
		float get_entity_screen_occupation(Ogre::Entity *entity);
		VisibilityHitPoint get_hit_point(QPoint screen_point, bool approximate_normal = false);
		Ogre::Entity *pick(QPoint screen_point, int search_radius = 3);
		void track_entity(Ogre::Entity *entity, QSet<Ogre::SubEntity *> filter_sub_entities = QSet<Ogre::SubEntity *>());		
		void untrack_entity(Ogre::Entity *entity);
		void hide_object(Ogre::MovableObject *object);		
		int get_update_count();
		void show_object(Ogre::MovableObject *object);

	private:
		void _clear();
		bool _create();
		bool _get_hit_point(int x, int y, VisibilityHitPoint &hit_point);

	private:		
		VisibilityServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		bool _created;
		QSize _buffer_size;
		Ogre::RenderTexture *_rtt;
		int *_pixel_counts;
		int *_random_indexes;
		int _max_entity_index;
		QHash<int, Ogre::Entity *> _entities;
		QSet<Ogre::MovableObject *> _hidden_objects;
		QHash<Ogre::Entity *, int> _indexes;
		QHash<Ogre::SubEntity *, int> _sub_indexes;
		QVector<Ogre::MovableObject *> _to_show_objects;
		Ogre::Technique *_technique_hide;
		Ogre::Technique *_technique_show;
		Ogre::TexturePtr _texture;
		Ogre::Matrix4 _last_inverse_view_mx;
		Ogre::Matrix4 _last_inverse_projection_mx;
		Ogre::Matrix4 _last_view_projection_mx;
		float _last_update;
		int _update_state;
		unsigned char *_buffer;
		Ogre::PixelBox _pixel_box;
		int _byte_per_pixel;
		int _previous_environment_visibility;
		int _update_count;		
		VisibilityHitPoint _last_hit_point;

		friend class ServiceManagerWorldPlugin;
	};

}

#endif //CYMO_VISIBILITY_SERVICE_H