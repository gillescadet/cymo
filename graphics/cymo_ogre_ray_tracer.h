//Gilles Cadet (August 2009)

#ifndef CYMO_OGRE_RAY_TRACER_H
#define CYMO_OGRE_RAY_TRACER_H

#include "cymo_graphics.h"

#include "cymo_ogre_hit_point.h"
#include "cymo_cache.h"

#include <QVector>

#include "OgreMath.h"
#include "OgreRay.h"
#include "OgreVector3.h"

class Ogre::Camera;
class Ogre::Entity;
class Ogre::RaySceneQuery;
class Ogre::SceneManager;

namespace CYMO
{

	class OgreEntityData;
	class OgreEntityDataManager;

	//OgreRayTracer
	class CYMO_GRAPHICS_API OgreRayTracer
	{

	public:
		OgreRayTracer(Ogre::SceneManager *scene_manager, OgreEntityDataManager *entity_data_manager, int cache_size = 5);
		virtual ~OgreRayTracer();		

	public:

		//clear cache
		void clear();

		//Check if there is a hit_point nearest than t_max
		bool check_occlusion_mesh(const Ogre::Ray &ray, Ogre::Real t_max, QVector<OgreHitPoint> &hit_points);

		//Check if there is a hit_point nearest than t_max
		bool check_occlusion_BB(const Ogre::Ray &ray, Ogre::Real t_max, QVector<OgreHitPoint> &hit_points);

		//Compute distance and barycentric coordinates intersection between a ray and a triangle
		Ogre::Real OgreRayTracer::intersect_triangle(
			const Ogre::Vector3 &org, 
			const Ogre::Vector3 &dir, 								 
			const Ogre::Vector3 &v0,
			const Ogre::Vector3 &v1,
			const Ogre::Vector3 &v2,
			Ogre::Vector2 &bary_coords) const;

		//Compute distance and barycentric coordinates intersection between a ray and a triangle
		//without checking if the hit point is located inside the triangle (no test branche => faster)
		Ogre::Real OgreRayTracer::intersect_triangle_no_check(
			const Ogre::Vector3 &org, 
			const Ogre::Vector3 &dir, 								 
			const Ogre::Vector3 &v0,
			const Ogre::Vector3 &v1,
			const Ogre::Vector3 &v2,
			Ogre::Vector2 &bary_coords) const;

		//Get ray camera
		Ogre::Ray ray_camera(const Ogre::Camera &camera, const Ogre::Viewport *viewport, QPoint pos);

		//Compute the nearest hit point between a ray and an entity
		//OgreHitPoint.distance == OgreHitPoint::NO_HIT_POINT <=> no hit point
		OgreHitPoint intersect_entity_mesh(const Ogre::Ray &ray, Ogre::Entity *entity);

		//Compute the nearest hit point between a ray and a vector of hitpoints (must be closest distance sorted)
		//OgreHitPoint.distance == OgreHitPoint::NO_HIT_POINT <=> no hit point
		OgreHitPoint *intersect_scene_mesh(const Ogre::Ray &ray, QVector<OgreHitPoint> &hit_points);

		//Return the number of hit point intersections with entities BB 
		//and fill the verctor with the closest distance sorted entities
		int intersect_scene_BB(const Ogre::Ray &ray, QVector<OgreHitPoint> &hit_points, Ogre::Entity *ignore_entity = NULL, bool sort_by_distance = true);

		void print_stats();

	private:
		void _garbage_cache();

	private:
		OgreEntityDataManager *_entity_data_manager;
		Ogre::Ray _ray;
		Ogre::RaySceneQuery *_ray_scene_query;
		Cache<Ogre::Entity *, OgreEntityData> _entity_data_cache;		

	};
}

#endif //CYMO_OGRE_RAY_TRACER_H