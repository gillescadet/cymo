//Gilles Cadet (March 2010)

#ifndef CYMO_VISIBILITY_SERVICE_INTERFACE_H
#define CYMO_VISIBILITY_SERVICE_INTERFACE_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector2.h"
#include "OgreVector3.h"
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_service.h"

#include <QPoint>
#include <QSet>

namespace Ogre
{
	class Entity;
}

namespace CYMO
{

	//VisibilityHitPoint
	struct VisibilityHitPoint
	{
	public:
		VisibilityHitPoint()
		{
			clear();
		}		
		void clear()
		{
			distance = -1.0f;
			entity = NULL;
			ground = false;
		}
		bool is_defined() const { return ground || entity; }
		bool is_empty() const { return distance == -1.0f; }
		bool is_entity() const { return entity; }
		bool is_ground() const { return ground; }		
	public:
		float distance;
		Ogre::Vector3 origin;
		Ogre::Vector3 position;
		Ogre::Vector3 normal;
		Ogre::Entity *entity;
		bool ground;
	};

	//VisibilityServiceInterface
	class VisibilityServiceInterface : public ServiceInterface
	{
	public: 
		virtual float get_buffer_error() = 0;
		virtual float get_entity_screen_occupation(Ogre::Entity *entity) = 0;
		virtual int get_entity_pixel_count(Ogre::Entity *entity) = 0;
		virtual Ogre::Entity *pick(QPoint screen_point, int search_radius = 3) = 0;
		virtual void track_entity(Ogre::Entity *entity, QSet<Ogre::SubEntity *> filter_sub_entities = QSet<Ogre::SubEntity *>()) = 0;	
		virtual void untrack_entity(Ogre::Entity *entity) = 0;
		virtual void hide_object(Ogre::MovableObject *object) = 0;
		virtual int get_update_count() = 0;
		virtual VisibilityHitPoint get_hit_point(QPoint screen_point, bool approximate_normal = false) = 0;
		virtual void show_object(Ogre::MovableObject *object) = 0;		
	};

}

#endif //CYMO_VISIBILITY_SERVICE_INTERFACE_H
