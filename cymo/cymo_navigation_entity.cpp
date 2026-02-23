//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreNode.h"
#include "OgreSubMesh.h"
//OGRE_END

#include "cymo_navigation_entity.h"

#include "cymo_ogre_entity_data.h"
#include "cymo_world.h"
#include "cymo_zone_manager.h"

#include <QtDebug>

#include "DetourStatNavMesh.h"
#include "DetourStatNavMeshBuilder.h"

#define CYMO_NAVIGATION_ENTITY_CELL_SIZE	0.05f
#define CYMO_NAVIGATION_ENTITY_CELL_HEIGHT	0.01f

#define CYMO_NAVIGATION_ENTITY_MAX_POLYS	256

//#define DEBUG_CYMO_NAVIGATION_ENTITY

namespace CYMO
{

	//NavigationEntityData
	class NavigationEntityData
	{
	public:
		NavigationEntityData(Ogre::Entity *entity, float cell_size, float cell_height);
		virtual ~NavigationEntityData();

	public:		
		void collect_zone_names(OgreEntityData *entity_data);
		bool initialise(OgreEntityData *entity_data);
		float get_hit_point(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, Ogre::Vector3 *hit_point);
		Ogre::Vector3 get_nearest_point(const Ogre::Vector3 &point);
		float get_nearest_wall(const Ogre::Vector3 &point, float radius, Ogre::Vector3 *hit_point, Ogre::Vector3 *hit_normal);
		QString get_zone_name(const Ogre::Vector3 &point);		
		bool get_path(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, QVector<Ogre::Vector3> *mid_points);
		bool optimise_path(QVector<Ogre::Vector3> *mid_points);
		
	private:
		static const Ogre::Vector3 _ext;

	private:
		Ogre::Entity *_entity;
		float _cell_size; 
		float _cell_height;
		dtStatNavMesh *_nav_mesh;
		Ogre::Vector3 _last_point;
		Ogre::Vector3 _last_clamped_point;
		int _last_poly;
		Ogre::AxisAlignedBox _box;
		QVector<QString> _zone_names;
		QVector<int> _triangle_zone_indexes;
		
	};

}

using namespace CYMO;

const Ogre::Vector3 NavigationEntityData::_ext = Ogre::Vector3(1.0f, 1.0f, 1.0f);

//NavigationEntityData
NavigationEntityData::NavigationEntityData(Ogre::Entity *entity, float cell_size, float cell_height) :
_entity(entity), 
_cell_size(cell_size), 
_cell_height(cell_height),
_nav_mesh(NULL)
{
	_last_point = Ogre::Vector3(FLT_MAX, FLT_MAX, FLT_MAX);
	_last_clamped_point = Ogre::Vector3(FLT_MAX, FLT_MAX, FLT_MAX);
}

NavigationEntityData::~NavigationEntityData()
{
	if (_nav_mesh)
		delete _nav_mesh;
}

static int _compare_vertex_xz(const void *v1, const void *v2)
{
	unsigned short *quantified_v1 = (unsigned short *)v1;
	unsigned short *quantified_v2 = (unsigned short *)v2;
	const int v1_32 = (quantified_v1[0] << 16) | quantified_v1[2];
	const int v2_32 = (quantified_v2[0] << 16) | quantified_v2[2];
	return v1_32 < v2_32 ? -1 : 1;
}

static int _compare_vertex_zx(const void *v1, const void *v2)
{
	unsigned short *quantified_v1 = (unsigned short *)v1;
	unsigned short *quantified_v2 = (unsigned short *)v2;
	const int v1_32 = (quantified_v1[2] << 16) | quantified_v1[0];
	const int v2_32 = (quantified_v2[2] << 16) | quantified_v2[0];
	return v1_32 < v2_32 ? -1 : 1;
}

bool NavigationEntityData::initialise(OgreEntityData *entity_data)
{
	if (_nav_mesh)
		return true;
	//get vertex transformation
	const Ogre::Vector3 entity_position = _entity->getParentNode()->_getDerivedPosition();
	const Ogre::Quaternion entity_orientation = _entity->getParentNode()->_getDerivedOrientation();
	const Ogre::Vector3 entity_scale = _entity->getParentNode()->_getDerivedScale();
	const float inv_cell_size = 1.0f / _cell_size, inv_cell_heigth = 1.0f / _cell_height;
	const Ogre::Vector3 cell_scale(inv_cell_size, inv_cell_heigth, inv_cell_size);
	//compute bounding box	
	for (int i = 0; i < entity_data->vertex_count; i++) { 
		Ogre::Vector3 vertex = entity_orientation * (entity_data->vertices[i] * entity_scale) + entity_position;
		_box.merge(vertex);
	}	
	const Ogre::Vector3 min = _box.getMinimum();
	//build unique vertex list
	QHash<quint64, unsigned short> vertex_keys;
	QVector<quint64> vertex_quantified_values;
	QVector<unsigned short> vertex_indexes;
	vertex_quantified_values.reserve(entity_data->vertex_count);	
	vertex_indexes.reserve(entity_data->vertex_count);	
	for (int i = 0; i < entity_data->vertex_count; i++) { //quantify
		Ogre::Vector3 vertex = (entity_orientation * (entity_data->vertices[i] * entity_scale) + entity_position - min) * cell_scale;
		//conversion to unsigned short
		const unsigned short part32 = (unsigned short)vertex.x;
		const unsigned short part16 = (unsigned short)vertex.y;
		const unsigned short part00 = (unsigned short)vertex.z;
		const quint64 vertex_key = ((quint64)part32 << 32) | (part16 << 16) | part00;		
		unsigned short vertex_id = vertex_keys.value(vertex_key, 0xFFFF);
		if (vertex_id == 0xFFFF) { //add unique index
			vertex_id = vertex_keys.size();
			vertex_keys.insert(vertex_key, vertex_id);
			vertex_quantified_values.append(vertex_key);
		}
		Q_ASSERT_X(vertex_id < 0xFFFF, "NavigationEntityData::NavigationEntityData", "index out of bounds");
		vertex_indexes.append(vertex_id);
	}
	//allocate data	
	const int vertex_count = vertex_quantified_values.size();
	unsigned short *verts = new unsigned short[vertex_count*3];
	const int triangle_count = entity_data->index_count/3;
	unsigned short *triangles = new unsigned short[triangle_count*3*2];
	unsigned short *meshes = new unsigned short[triangle_count*4];
	unsigned char *detailed_triangles = new unsigned char[triangle_count*4];	
	//fill vertices	
	for (int i = 0; i < vertex_count; i++) {
		unsigned short *quantified_vertex = &verts[3*i];
		const quint64 quantified_value = vertex_quantified_values[i];
		//conversion to unsigned short
		quantified_vertex[0] = (quantified_value >> 32) & 0xFFFF;
		quantified_vertex[1] = (quantified_value >> 16) & 0xFFFF;
		quantified_vertex[2] = quantified_value & 0xFFFF;
	}
	//build edge list
	QHash<int, int> edges;
	for (int i = 0; i < triangle_count; i++) {
		unsigned long *index = &entity_data->indices[3*i];
		for (int k = 0; k < 3; k++) {
			const unsigned short v1 = vertex_indexes[index[k]];
			const unsigned short v2 = vertex_indexes[index[(k+1)%3]];
			const int edge_key = v1 < v2 ? ((v1<<16)|v2) : ((v2<<16)|v1);
			int triangle_edge = edges.value(edge_key, 0xFFFFFFFF);
			triangle_edge = triangle_edge == 0xFFFFFFFF ? (0xFFFF0000 | i) : ((i << 16) | (triangle_edge & 0xFFFF));
			edges[edge_key] = triangle_edge;
		}
	}	
	//fill triangles
	for (int i = 0; i < triangle_count; i++) {
		unsigned long *index = &entity_data->indices[3*i];
		unsigned short *t = &triangles[i*3*2];
		for (int k = 0; k < 3; k++) //first: indices
			t[k] = vertex_indexes[index[k]];
		t += 3;
		for (int k = 0; k < 3; k++) { //second: connexities
			const unsigned short v1 = vertex_indexes[index[k]];
			const unsigned short v2 = vertex_indexes[index[(k+1)%3]];
			const int edge_key = v1 < v2 ? ((v1<<16)|v2) : ((v2<<16)|v1);
			const int triangle_edge = edges.value(edge_key, 0xFFFFFFFF);
			const unsigned short connex_triangle_id = (triangle_edge & 0xFFFF) == i ? (triangle_edge >> 16) : (triangle_edge & 0xFFFF);
			t[k] = connex_triangle_id;
		}
	}
#ifdef DEBUG_CYMO_NAVIGATION_ENTITY 
	FILE *f = fopen("export.nav_mesh.xml", "wt");
	fprintf(f, "<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\n");
	fprintf(f, "<nav_mesh version=\"1.0\" cell_size=\"%g\" cell_height=\"%g\">\n", _cell_size, _cell_height);
	fprintf(f, "\t<triangles count=\"%d\">\n", triangle_count);
	for (int i = 0; i < triangle_count; i++) {
		//fill triangle
		unsigned long *index = &entity_data->indices[3*i];
		unsigned short first_vertex_index = vertex_indexes[index[0]];
		for (int k = 1; k < 3; k++) //the first vertex index must be the smaller
			first_vertex_index = __min(first_vertex_index, vertex_indexes[index[k]]);
		fprintf(f, "\t\t<triangle>\n");
		for (int k = 0; k < 3; k++) {
			unsigned short vertex_index = vertex_indexes[index[k]];
			unsigned short *quantified_vertex = &verts[3*vertex_index];
			Ogre::Vector3 v(
				quantified_vertex[0] * _cell_size + min.x,
				quantified_vertex[1] * _cell_height + min.y,
				quantified_vertex[2] * _cell_size + min.z);
			fprintf(f, "\t\t\t<vertex x=\"%g\" y=\"%g\" z=\"%g\"/>\n", v.x, v.y, v.z);
		}
		fprintf(f, "\t\t</triangle>\n");
	}
	fprintf(f, "\t</triangles>\n");
	fprintf(f, "</nav_mesh>\n");
	fclose(f);
#endif
	//fill deltailed polys: obvious version
	for (int i = 0; i < triangle_count; i++) {
		//fill mesh
		unsigned short *mesh = &meshes[4*i];
		mesh[0] = 0; //first vertex index: unused until vertices are shared with normal polys
		mesh[1] = 3; //vertex count
		mesh[2] = i; //first triangle index
		mesh[3] = 1; //triangle count
		//fill triangle
		unsigned char *dt = &detailed_triangles[4*i];		
		for (int k = 0; k < 3; k++)
			dt[k] = k;
		dt[3] = 0; //unused
	}	
	//create nav mesh data
	unsigned char *nav_mesh_data = NULL;
	int nav_mesh_data_size = 0;
	if (dtCreateNavMeshData(
		verts, vertex_count,
		triangles, triangle_count, 3,
		_box.getMinimum().ptr(), _box.getMaximum().ptr(), _cell_size, _cell_height,
		meshes, (float *)!NULL, 0, //do not set NULL pointer even if there is no dverts
		detailed_triangles, triangle_count,		
		&nav_mesh_data, &nav_mesh_data_size)) {
			_nav_mesh = new dtStatNavMesh();
			if (!_nav_mesh->init(nav_mesh_data, nav_mesh_data_size, true)) {
				delete _nav_mesh;
				_nav_mesh = NULL;
			}
	}
	//free data
	delete [] verts;
	delete [] triangles;
	delete [] meshes;
	delete [] detailed_triangles;
	return _nav_mesh != NULL;
}

void NavigationEntityData::collect_zone_names(OgreEntityData *entity_data)
{
	//collect zone names
	QHash<QString, int> zone_indexes;
	const Ogre::MeshPtr mesh = _entity->getMesh();
	for (unsigned short i = 0; i < mesh->getNumSubMeshes(); ++i) {
		Ogre::SubMesh* submesh = mesh->getSubMesh(i);
		Ogre::IndexData* index_data = submesh->indexData;
		const int submesh_triangle_count = index_data->indexCount / 3;
		const QString zone_name = QString::fromStdString(submesh->getMaterialName());
		int zone_index = zone_indexes.value(zone_name, -1);
		if (zone_index < 0) {
			zone_index = _zone_names.size();
			zone_indexes.insert(zone_name, zone_index);
			_zone_names.append(zone_name);
			ZoneManager::instance()->set_description(zone_name, zone_name);
		}
		for (int j = 0; j < submesh_triangle_count; j++)
			_triangle_zone_indexes.append(zone_index);
	}
}
	
Ogre::Vector3 NavigationEntityData::get_nearest_point(const Ogre::Vector3 &point)
{		

	if (point == _last_point || point == _last_clamped_point) //use cache value
		return _last_clamped_point;
	//compute	
	dtStatPolyRef poly = _nav_mesh->findNearestPoly(point.ptr(), _ext.ptr(), _last_clamped_point.ptr());
	_last_poly = poly;
	_last_point = point;
	if (poly)
		return _last_clamped_point;
	//nearest point on the entity
	_last_clamped_point.x = __max(point.x, _box.getMinimum().x);
	_last_clamped_point.x = __min(point.x, _box.getMaximum().x);
	_last_clamped_point.y = _box.getMaximum().y;
	_last_clamped_point.z = __max(point.z, _box.getMinimum().z);
	_last_clamped_point.z = __min(point.z, _box.getMaximum().z);
	return _last_clamped_point;
}

float NavigationEntityData::get_nearest_wall(const Ogre::Vector3 &point, float radius, Ogre::Vector3 *hit_point, Ogre::Vector3 *hit_normal)
{
	Ogre::Vector3 clamped_point;
	dtStatPolyRef poly = _nav_mesh->findNearestPoly(point.ptr(), _ext.ptr(), clamped_point.ptr());
	if (!poly)
		return 0;
	const float t = _nav_mesh->findDistanceToWall(poly, clamped_point.ptr(), radius, hit_point->ptr(), hit_normal->ptr());
	return t;

}

QString NavigationEntityData::get_zone_name(const Ogre::Vector3 &point)
{
	dtStatPolyRef poly;
	if (point == _last_point || point == _last_clamped_point) //use cache value
		poly = _last_poly;
	else
		poly = _nav_mesh->findNearestPoly(point.ptr(), _ext.ptr());
	if (poly) {
		const int triangle_index = _nav_mesh->getPolyIndexByRef(poly);
		if (triangle_index >= 0 && triangle_index < _triangle_zone_indexes.size())
			return _zone_names[_triangle_zone_indexes[triangle_index]];
	}
	return "";
}

bool NavigationEntityData::get_path(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, QVector<Ogre::Vector3> *mid_points)
{
	Ogre::Vector3 clamped_from_point, clamped_to_point;
	dtStatPolyRef from_poly = _nav_mesh->findNearestPoly(from_point.ptr(), _ext.ptr(), clamped_from_point.ptr());
	if (!from_poly)
		return false;
	dtStatPolyRef to_poly = _nav_mesh->findNearestPoly(to_point.ptr(), _ext.ptr(), clamped_to_point.ptr());
	if (!to_poly)
		return false;
	dtStatPolyRef mid_polys[CYMO_NAVIGATION_ENTITY_MAX_POLYS];
	const int path_size = _nav_mesh->findPath(from_poly, to_poly, clamped_from_point.ptr(), clamped_to_point.ptr(), mid_polys, CYMO_NAVIGATION_ENTITY_MAX_POLYS);
	if (!path_size)
		return false;
	float mid_vertices[3 * CYMO_NAVIGATION_ENTITY_MAX_POLYS];
	const int vertex_count = _nav_mesh->findStraightPath(clamped_from_point.ptr(), clamped_to_point.ptr(), mid_polys, path_size, mid_vertices, CYMO_NAVIGATION_ENTITY_MAX_POLYS);
	if (!vertex_count)
		 return false;
	mid_points->reserve(vertex_count);
	for (int i = 0; i < vertex_count; i++)
		mid_points->append(Ogre::Vector3(&mid_vertices[3*i]));
	return true;
}

bool NavigationEntityData::optimise_path(QVector<Ogre::Vector3> *mid_points)
{
	bool reduced = false;
	int first_point = 0;
	static const Ogre::Vector3 not_valid_point(FLT_MAX);
	while (first_point < mid_points->size()) {
		for (int last_point = mid_points->size()-1; last_point > first_point + 1; --last_point) {
			if (get_hit_point(mid_points->at(first_point), mid_points->at(last_point), NULL) == 1.0f) { //no hit: reduce path				
				for (int i = first_point+1; i < last_point; i++) //invalid all between points
					(*mid_points)[i] = not_valid_point; 
				reduced = true;
				first_point = last_point-1; //continue with the last point (-1 because there is an increment below)
				break;
			}
		}
		first_point++;
	}
	if (reduced) {
		int offset = 0;
		for (int i = 0; i < mid_points->size(); i++) {
			if (mid_points->at(i) == not_valid_point)
				offset++;
			else if (offset)
				(*mid_points)[i-offset] = mid_points->at(i);
		}
		if (offset)
			mid_points->resize(mid_points->size()-offset);
	}
	return reduced;
}

float  NavigationEntityData::get_hit_point(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, Ogre::Vector3 *hit_point)
{
	dtStatPolyRef from_poly = _nav_mesh->findNearestPoly(from_point.ptr(), _ext.ptr());
	if (!from_poly)
		return 0;
	float t;
	_nav_mesh->raycast(from_poly, from_point.ptr(), to_point.ptr(), t, NULL, 0);
	if (t > 0 && hit_point)
		*hit_point = from_point + (to_point - from_point) * t;
	return t;
}

//NavigationEntity

NavigationEntity::NavigationEntity(const QString &name, const QString &scene, Ogre::Entity *entity) : Navigation(name, scene),
_entity(entity),
_d(new NavigationEntityData(entity, CYMO_NAVIGATION_ENTITY_CELL_SIZE, CYMO_NAVIGATION_ENTITY_CELL_HEIGHT)),
_initialised(false)
{
	_create();
}

NavigationEntity::~NavigationEntity()
{
	delete _d;
}

void NavigationEntity::_create()
{
	QVector<Ogre::VertexElementSemantic> sems;
	sems.append(Ogre::VES_POSITION);
	//get entity data
	OgreEntityData *entity_data = World::instance()->_get_entity_data(_entity, &sems);
	//init data
	if (_d->initialise(entity_data)) {
		_d->collect_zone_names(entity_data);
		_initialised = true;
	}
	//release entity data
	World::instance()->_release_entity_data(entity_data);
}

Ogre::Vector3 NavigationEntity::get_nearest_point(const Ogre::Vector3 &point)
{
	if (!_initialised)
		return point;
	return _d->get_nearest_point(point);
}

float NavigationEntity::get_nearest_wall(const Ogre::Vector3 &point, float radius, Ogre::Vector3 *hit_point, Ogre::Vector3 *hit_normal)
{
	if (!_initialised)
		return 0;
	return _d->get_nearest_wall(point, radius, hit_point, hit_normal);
}

bool NavigationEntity::get_path(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, QVector<Ogre::Vector3> *mid_points)
{
	if (!_initialised)
		return false;
	return _d->get_path(from_point, to_point, mid_points);
}

QString NavigationEntity::get_zone_name(const Ogre::Vector3 &point)
{
	if (!_initialised)
		return "undefined";
	return _d->get_zone_name(point);
}

float NavigationEntity::get_hit_point(const Ogre::Vector3 &from_point, const Ogre::Vector3 &to_point, Ogre::Vector3 *hit_point)
{
	if (!_initialised)
		return 0;
	return _d->get_hit_point(from_point, to_point, hit_point);
}

bool NavigationEntity::optimise_path(QVector<Ogre::Vector3> *mid_points)
{
	if (!_initialised)
		return false;
	return _d->optimise_path(mid_points);
}