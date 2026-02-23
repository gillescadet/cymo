//Gilles Cadet (August 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
#include "OgreEntity.h"
#include "OgrePrerequisites.h"
#include "OgreSceneManager.h"
#include "OgreViewport.h"
//OGRE_END

#include "cymo_ogre_ray_tracer.h"
#include "cymo_ogre_entity_data.h"
#include "cymo_ogre_entity_data_manager.h"
#include "cymo_system.h"

#include <QtDebug>

#include <limits>

using namespace CYMO;

//#define DEBUG_OGRE_RAY_TRACER

#ifdef DEBUG_OGRE_RAY_TRACER

#define CHRONO_INTERSECT_SCENE_BB		0
#define CHRONO_INTERSECT_SCENE_MESH		1
#define CHRONO_CHECK_OCCLUSION_BB		2
#define CHRONO_CHECK_OCCLUSION_MESH		3
#define CHRONO_COUNT					4
int _CHRONOS[CHRONO_COUNT][2] = {0};
char *_CHRONO_NAMES[CHRONO_COUNT] = {
	"CHRONO_INTERSECT_SCENE_BB",
	"CHRONO_INTERSECT_SCENE_MESH",
	"CHRONO_CHECK_OCCLUSION_BB",
	"CHRONO_CHECK_OCCLUSION_MESH"};

#endif

#define REAL_EPSILON std::numeric_limits<Ogre::Real>::epsilon()

const Ogre::Real CYMO::OgreHitPoint::NO_HIT_POINT = std::numeric_limits<Ogre::Real>::max();

OgreRayTracer::OgreRayTracer(Ogre::SceneManager *scene_manager, OgreEntityDataManager *entity_data_manager, int cache_size) : 
_entity_data_manager(entity_data_manager),
_ray_scene_query(scene_manager->createRayQuery(Ogre::Ray())),
_entity_data_cache(cache_size)
{
}

OgreRayTracer::~OgreRayTracer()
{
	clear();
}

void OgreRayTracer::clear()
{ 
	_ray_scene_query->clearResults();
	_entity_data_cache.clear();
	_garbage_cache();
}

Ogre::Ray OgreRayTracer::ray_camera(const Ogre::Camera &camera, const Ogre::Viewport *viewport, QPoint pos)
{
	return camera.getCameraToViewportRay(
		(Ogre::Real)pos.x() / viewport->getActualWidth(), 
		(Ogre::Real)pos.y() / viewport->getActualHeight());
}

Ogre::Real OgreRayTracer::intersect_triangle(const Ogre::Vector3 &org, 
									   const Ogre::Vector3 &dir, 								 
									   const Ogre::Vector3 &v0,
									   const Ogre::Vector3 &v1,
									   const Ogre::Vector3 &v2,
									   Ogre::Vector2 &bary_coords) const
{
	const Ogre::Vector3 edge1 = v1 - v0;
	const Ogre::Vector3 edge2 = v2 - v0;
	const Ogre::Vector3 pvec = dir.crossProduct(edge2);
	const Ogre::Real det = edge1.dotProduct(pvec);
	if (fabs(det) < REAL_EPSILON) return OgreHitPoint::NO_HIT_POINT;
	const Ogre::Real inv_det = 1.0 / det;
	const Ogre::Vector3 tvec = org - v0;
	const Ogre::Real beta = tvec.dotProduct(pvec) * inv_det;
	if (beta < -REAL_EPSILON) return OgreHitPoint::NO_HIT_POINT;
	const Ogre::Vector3 qvec = tvec.crossProduct(edge1);
	const float gamma = dir.dotProduct(qvec) * inv_det;
	if (gamma < -REAL_EPSILON  || (1 - beta - gamma) < -REAL_EPSILON) return OgreHitPoint::NO_HIT_POINT;
	bary_coords[0] = beta;
	bary_coords[1] = gamma;
	return edge2.dotProduct(qvec) * inv_det;
}

Ogre::Real OgreRayTracer::intersect_triangle_no_check(const Ogre::Vector3 &org, 
												const Ogre::Vector3 &dir, 								 
												const Ogre::Vector3 &v0,
												const Ogre::Vector3 &v1,
												const Ogre::Vector3 &v2,
												Ogre::Vector2 &bary_coords) const
{
	const Ogre::Vector3 edge1 = v1 - v0;
	const Ogre::Vector3 edge2 = v2 - v0;
	const Ogre::Vector3 pvec = dir.crossProduct(edge2);
	const Ogre::Real det = edge1.dotProduct(pvec);
	const Ogre::Real inv_det = 1.0 / det;
	const Ogre::Vector3 tvec = org - v0;
	const Ogre::Real beta = tvec.dotProduct(pvec) * inv_det;
	const Ogre::Vector3 qvec = tvec.crossProduct(edge1);
	const float gamma = dir.dotProduct(qvec) * inv_det;
	bary_coords[0] = beta;
	bary_coords[1] = gamma;
	return edge2.dotProduct(qvec) * inv_det;
}

OgreHitPoint OgreRayTracer::intersect_entity_mesh(const Ogre::Ray &ray, Ogre::Entity *entity)
{
	static QVector<Ogre::VertexElementSemantic> sem_filters;
	if (sem_filters.isEmpty()) {
		sem_filters.append(Ogre::VES_POSITION);
		sem_filters.append(Ogre::VES_TEXTURE_COORDINATES);
	}
	//Get entity data
	OgreEntityData *entity_data = _entity_data_cache.take(entity);
	if (!entity_data)
		entity_data = _entity_data_manager->get_entity_data(entity, &sem_filters);	
	//Look for the closest hit point
	OgreHitPoint hit;
	hit.distance = OgreHitPoint::NO_HIT_POINT;
	unsigned long *closest_id;
	Ogre::Vector2 closest_bary_coords;
	const unsigned long *last_id = entity_data->indices + entity_data->index_count;
	const Ogre::Vector3 *vertices = entity_data->vertices;	
	const Ogre::Vector3 ray_org = ray.getOrigin();
	const Ogre::Vector3 ray_dir = ray.getDirection();
	const Ogre::Vector3 &position = entity->getParentNode()->_getDerivedPosition();
	const Ogre::Quaternion &orient = entity->getParentNode()->_getDerivedOrientation();
	const Ogre::Vector3 &scale = entity->getParentNode()->_getDerivedScale();
	for (unsigned long *id = entity_data->indices; id < last_id; id += 3) {
		Ogre::Vector2 bary_coords;
		const Ogre::Real t = intersect_triangle(ray_org, ray_dir, 
			(orient * (vertices[id[0]] * scale)) + position, 
			(orient * (vertices[id[1]] * scale)) + position, 
			(orient * (vertices[id[2]] * scale)) + position, 
			bary_coords);
		if (t >= 0 && t < hit.distance) {
			hit.distance = t - REAL_EPSILON;
			closest_id = id;
			closest_bary_coords = bary_coords;		
		}
	}
	if (hit.distance < OgreHitPoint::NO_HIT_POINT) {
		hit.position = ray_org + ray_dir * hit.distance;
		const Ogre::Vector2 *tex_coords = entity_data->tex_coords;
		const Ogre::Vector2 
			&uv0 = tex_coords[closest_id[0]], 
			&uv1 = tex_coords[closest_id[1]], 
			&uv2 = tex_coords[closest_id[2]];
		const Ogre::Real beta = closest_bary_coords[0], gamma = closest_bary_coords[1], alpha = 1 - beta - gamma;		
		hit.tex_coords[0] = uv0[0] * alpha + uv1[0] * beta + uv2[0] * gamma;
		hit.tex_coords[1] = uv0[1] * alpha + uv1[1] * beta + uv2[1] * gamma;
		hit.entity = entity;
	}
	//Insert entity data in cache
	_entity_data_cache.insert(entity, entity_data);
	_garbage_cache();
	return hit;
}

OgreHitPoint *OgreRayTracer::intersect_scene_mesh(const Ogre::Ray &ray, QVector<OgreHitPoint> &hit_points)
{
#ifdef DEBUG_OGRE_RAY_TRACER
	const Time64 start = sys->chrono_us();
#endif
	if (hit_points.isEmpty()) {
#ifdef DEBUG_OGRE_RAY_TRACER
		const Time64 stop = sys->chrono_us();
		_CHRONOS[CHRONO_INTERSECT_SCENE_MESH][0]++;
		_CHRONOS[CHRONO_INTERSECT_SCENE_MESH][1] += stop - start;
#endif
		return NULL;
	}
	OgreHitPoint *closest_hit_point = &hit_points[0];
	if (closest_hit_point->entity) //if it's not a world hit point
		*closest_hit_point = intersect_entity_mesh(ray, closest_hit_point->entity);
	for (int i = 1; i < hit_points.size(); i++) {		
		OgreHitPoint &hit = hit_points[i];
		if (hit.entity) {
			const Ogre::AxisAlignedBox aabb = hit.entity->getWorldBoundingBox();
			Ogre::Real tmin, tmax;
			if (Ogre::Math::intersects(ray, aabb, &tmin, &tmax)) {
				tmin = __max(tmin, 0.0);
				tmax = __min(tmax, closest_hit_point->distance);
				if (tmin > tmax) 
					continue;
				hit = intersect_entity_mesh(ray, hit.entity);
				if (hit.distance < closest_hit_point->distance) 
					closest_hit_point = &hit;
			}
		}
		else { //world hit point
			if (hit.distance < closest_hit_point->distance) 
					closest_hit_point = &hit;
		}
	}
#ifdef DEBUG_OGRE_RAY_TRACER
	const Time64 stop = sys->chrono_us();
	_CHRONOS[CHRONO_INTERSECT_SCENE_MESH][0]++;
	_CHRONOS[CHRONO_INTERSECT_SCENE_MESH][1] += stop - start;
#endif
	if (closest_hit_point->distance == OgreHitPoint::NO_HIT_POINT) 
		return NULL;
	return closest_hit_point;
}

bool OgreRayTracer::check_occlusion_mesh(const Ogre::Ray &ray, Ogre::Real t_max, QVector<OgreHitPoint> &hit_points)
{
#ifdef DEBUG_OGRE_RAY_TRACER
	const Time64 start = sys->chrono_us();
#endif
	if (hit_points.isEmpty()) {
#ifdef DEBUG_OGRE_RAY_TRACER
		const Time64 stop = sys->chrono_us();
		_CHRONOS[CHRONO_CHECK_OCCLUSION_MESH][0]++;
		_CHRONOS[CHRONO_CHECK_OCCLUSION_MESH][1] += stop - start;
#endif
		return false;
	}
	for (int i = 0; i < hit_points.size(); i++) {		
		OgreHitPoint &hit = hit_points[i];
		if (hit.entity) {
			const Ogre::AxisAlignedBox aabb = hit.entity->getWorldBoundingBox();
			Ogre::Real t_in, t_out;
			if (Ogre::Math::intersects(ray, aabb, &t_in, &t_out)) {
				t_in = __max(t_in, 0.0);
				t_out = __min(t_out, t_max);
				if (t_in > t_out) 
					continue;
				hit = intersect_entity_mesh(ray, hit.entity);
				if (hit.distance < t_max) {
#ifdef DEBUG_OGRE_RAY_TRACER
					const Time64 stop = sys->chrono_us();
					_CHRONOS[CHRONO_CHECK_OCCLUSION_MESH][0]++;
					_CHRONOS[CHRONO_CHECK_OCCLUSION_MESH][1] += stop - start;
#endif					
					return true;
				}
			}
		}
		else if (hit.distance < t_max) { //world hit point
#ifdef DEBUG_OGRE_RAY_TRACER
			const Time64 stop = sys->chrono_us();
			_CHRONOS[CHRONO_CHECK_OCCLUSION_MESH][0]++;
			_CHRONOS[CHRONO_CHECK_OCCLUSION_MESH][1] += stop - start;
#endif
			return true;
		}
	}
#ifdef DEBUG_OGRE_RAY_TRACER
	const Time64 stop = sys->chrono_us();
	_CHRONOS[CHRONO_CHECK_OCCLUSION_MESH][0]++;
	_CHRONOS[CHRONO_CHECK_OCCLUSION_MESH][1] += stop - start;
#endif
	return false;
}

bool OgreRayTracer::check_occlusion_BB(const Ogre::Ray &ray, Ogre::Real t_max, QVector<OgreHitPoint> &hit_points)
{
#ifdef DEBUG_OGRE_RAY_TRACER
	const Time64 start = sys->chrono_us();
#endif
	if (hit_points.isEmpty()) {
#ifdef DEBUG_OGRE_RAY_TRACER
		const Time64 stop = sys->chrono_us();
		_CHRONOS[CHRONO_CHECK_OCCLUSION_BB][0]++;
		_CHRONOS[CHRONO_CHECK_OCCLUSION_BB][1] += stop - start;
#endif
		return false;
	}
	for (int i = 0; i < hit_points.size(); i++) {		
		OgreHitPoint &hit = hit_points[i];
		if (hit.entity) {
			const Ogre::AxisAlignedBox aabb = hit.entity->getWorldBoundingBox();
			Ogre::Real t_in, t_out;
			if (Ogre::Math::intersects(ray, aabb, &t_in, &t_out)) {
				if (t_out < t_max) {
#ifdef DEBUG_OGRE_RAY_TRACER
					const Time64 stop = sys->chrono_us();
					_CHRONOS[CHRONO_CHECK_OCCLUSION_BB][0]++;
					_CHRONOS[CHRONO_CHECK_OCCLUSION_BB][1] += stop - start;
#endif
					return true;
				}
				t_in = __max(t_in, 0.0);
				t_out = __min(t_out, t_max);
				if (t_in > t_out)
					continue;				
			}
		}
		else if (hit.distance < t_max) { //world hit point
#ifdef DEBUG_OGRE_RAY_TRACER
			const Time64 stop = sys->chrono_us();
			_CHRONOS[CHRONO_CHECK_OCCLUSION_BB][0]++;
			_CHRONOS[CHRONO_CHECK_OCCLUSION_BB][1] += stop - start;
#endif
			return true;
		}
	}
#ifdef DEBUG_OGRE_RAY_TRACER
	const Time64 stop = sys->chrono_us();
	_CHRONOS[CHRONO_CHECK_OCCLUSION_BB][0]++;
	_CHRONOS[CHRONO_CHECK_OCCLUSION_BB][1] += stop - start;
#endif
	return false;
}

int OgreRayTracer::intersect_scene_BB(const Ogre::Ray &ray, QVector<OgreHitPoint> &hit_points, Ogre::Entity *ignore_entity, bool sort_by_distance)
{
#ifdef DEBUG_OGRE_RAY_TRACER
	const Time64 start = sys->chrono_us();
#endif
	_ray_scene_query->setRay(ray);
	_ray_scene_query->setSortByDistance(sort_by_distance);
	Ogre::RaySceneQueryResult &result = _ray_scene_query->execute();
	for (size_t i = 0; i < result.size(); i++) {
		const Ogre::RaySceneQueryResultEntry &e = result[i];
		if (e.movable) {
			if (e.movable->getMovableType() == "Entity" && e.movable != ignore_entity)
				hit_points.append(OgreHitPoint(static_cast<Ogre::Entity *>(e.movable), e.distance));
		}
		else if (e.worldFragment) {
			if (e.worldFragment->fragmentType == Ogre::SceneQuery::WFT_SINGLE_INTERSECTION) {
				//entity is set to NULL
				OgreHitPoint hit;
				hit.entity = NULL;
				hit.distance = (e.worldFragment->singleIntersection - ray.getOrigin()).length();
				hit.position = e.worldFragment->singleIntersection;
				hit.tex_coords[0] = hit.position.x;
				hit.tex_coords[1] = hit.position.z;
				hit_points.append(hit);
			}
		}
	}
#ifdef DEBUG_OGRE_RAY_TRACER
	const Time64 stop = sys->chrono_us();
	_CHRONOS[CHRONO_INTERSECT_SCENE_BB][0]++;
	_CHRONOS[CHRONO_INTERSECT_SCENE_BB][1] += stop - start;
#endif
	return hit_points.size();
}

void OgreRayTracer::_garbage_cache()
{
	for (int i = 0; i < _entity_data_cache.to_delete_size(); i++)
		_entity_data_manager->release_entity_data(_entity_data_cache.to_delete_item(i));
	_entity_data_cache.to_delete_clear();
}

void OgreRayTracer::print_stats()
{
#ifdef DEBUG_OGRE_RAY_TRACER
	for (int i = 0; i < CHRONO_COUNT; i++) {
		qDebug() << QString::fromAscii(_CHRONO_NAMES[i]) + ", count " + qNum(_CHRONOS[i][0]) + ", ave " + qNum((float)_CHRONOS[i][1] * 0.001f / _CHRONOS[i][0]);
		_CHRONOS[i][0] = 0;
		_CHRONOS[i][1] = 0;
	}
#endif
}