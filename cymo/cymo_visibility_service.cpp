//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
#include "OgreEntity.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreRenderable.h"
#include "OgreSceneManager.h"
#include "OgreSubEntity.h"
#include "OgreTextureManager.h"
//OGRE_END

#include "cymo_visibility_service.h"

#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_environment_service_interface.h"
#include "cymo_ground_service_interface.h"
#include "cymo_world.h"

#include <QStringList>
#include <QtDebug>

#define CYMO_VISIBILITY_DISTANCE_MAX			1000
#define CYMO_VISIBILITY_MAX_GROUND_DISTANCE		0.1

#ifdef NDEBUG

#define CYMO_VISIBILITY_SERVICE_RESOLUTION		256
#define CYMO_VISIBILITY_SERVICE_UPDATE_DELAY	0.25f

#else

#define CYMO_VISIBILITY_SERVICE_RESOLUTION		128
#define CYMO_VISIBILITY_SERVICE_UPDATE_DELAY	0.25f

#endif

//#define DEBUG_CYMO_VISIBILITY_SERVICE

namespace CYMO
{
	
	//VisibilityServiceWrapper
	class VisibilityServiceWrapper : public VisibilityServiceInterface
	{
	public:
		VisibilityServiceWrapper(AsynchronousMethodQueue *queue, VisibilityService *service) : ami(queue, service) {}

	private: //overriden from VisibilityServiceInterface	
		
		float get_buffer_error()
		{
			return ami.invoke(&VisibilityServiceInterface::get_buffer_error);
		}

		int get_entity_pixel_count(Ogre::Entity *entity)
		{
			return ami.invoke(&VisibilityServiceInterface::get_entity_pixel_count, entity);
		}

		float get_entity_screen_occupation(Ogre::Entity *entity)
		{
			return ami.invoke(&VisibilityServiceInterface::get_entity_screen_occupation, entity);
		}
		
		int get_update_count()
		{
			return ami.invoke(&VisibilityServiceInterface::get_update_count);
		}

		VisibilityHitPoint get_hit_point(QPoint screen_point, bool approximate_normal = false)
		{
			return ami.invoke(&VisibilityServiceInterface::get_hit_point, screen_point, approximate_normal);
		}
		
		void hide_object(Ogre::MovableObject *object)
		{
			return ami.invoke(&VisibilityServiceInterface::hide_object, object);
		}

		Ogre::Entity *pick(QPoint screen_point, int search_radius = 3)
		{
			return ami.invoke(&VisibilityServiceInterface::pick, screen_point, search_radius);
		}

		void track_entity(Ogre::Entity *entity, QSet<Ogre::SubEntity *> filter_sub_entities = QSet<Ogre::SubEntity *>())
		{
			return ami.invoke(&VisibilityServiceInterface::track_entity, entity, filter_sub_entities);
		}

		void show_object(Ogre::MovableObject *object)
		{
			return ami.invoke(&VisibilityServiceInterface::show_object, object);
		}
		
		void untrack_entity(Ogre::Entity *entity)
		{
			return ami.invoke(&VisibilityServiceInterface::untrack_entity, entity);
		}		
		

	private:
		AsynchronousMethodInvoker<VisibilityServiceInterface> ami;
	};

}

using namespace CYMO;

//VisibilityService

VisibilityService::VisibilityService(const QString &name) : Service(name),
_initialised(false),
_started(false),
_buffer_size(CYMO_VISIBILITY_SERVICE_RESOLUTION, CYMO_VISIBILITY_SERVICE_RESOLUTION),
_pixel_counts(0),
_random_indexes(0),
_buffer(NULL),
_max_entity_index(0),
_last_update(0.0f),
_update_state(0),
_created(false),
_update_count(0)
{
	_wrapper = new VisibilityServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

VisibilityService::~VisibilityService()
{
	_clear();
	delete _wrapper;
}

QStringList VisibilityService::accepted_events()
{
	return QStringList();
}

void VisibilityService::event(Event *event)
{
	return;
}

void VisibilityService::get_statistics(KeyValueList &stats)
{
	//TODO
}

static int _compare_index(const void *i1, const void *i2)
{
	return 1 - 2 * (rand() & 1);
}

bool VisibilityService::initialise(const KeyValueList &params)
{
	if (_started)
		return false;	
	_random_indexes = new int[MAX_ENTITY_COUNT];
	for (int i = 0; i < MAX_ENTITY_COUNT; i++)
		_random_indexes[i] = i;
	qsort(_random_indexes, MAX_ENTITY_COUNT-1, sizeof(int), _compare_index);
	_initialised = true;
	return _initialised;
}

bool VisibilityService::is_started() const
{
	return _started;
}

VisibilityServiceInterface *VisibilityService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void VisibilityService::start()
{
	if (!_initialised || _started)
		return;	
	_started = true;
}

bool VisibilityService::_create()
{
	Ogre::ResourcePtr ressource = Ogre::MaterialManager::getSingleton().load("visibility", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
	if (ressource.isNull()) {
		qWarning() << "[VisibilityService::_create] visibility material not found";
		return false;
	}
	_technique_hide = static_cast<Ogre::MaterialPtr>(ressource)->getTechnique("hide");
	_technique_show = static_cast<Ogre::MaterialPtr>(ressource)->getTechnique("show");
	_texture = Ogre::TextureManager::getSingleton().createManual("visibility_buffer_texture", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, 
		Ogre::TEX_TYPE_2D, _buffer_size.width(), _buffer_size.height(), 0, Ogre::PF_A8R8G8B8, Ogre::TU_RENDERTARGET);
	Ogre::HardwarePixelBufferSharedPtr pixel_buffer = _texture->getBuffer();	
	_rtt = pixel_buffer->getRenderTarget();
	_rtt->setAutoUpdated(false);		
    _rtt->setPriority(0);                                       
	_rtt->addListener(this);    	
	Ogre::Viewport *viewport = _rtt->addViewport(World::instance()->_get_camera());
	viewport->setClearEveryFrame(true);
	viewport->setOverlaysEnabled(false);	
	viewport->setSkiesEnabled(false);
	viewport->setMaterialScheme("visibility");
	viewport->setBackgroundColour(Ogre::ColourValue::White);
	_buffer = new unsigned char[_texture->getBuffer()->getSizeInBytes()];
	_pixel_box = Ogre::PixelBox(pixel_buffer->getWidth(), pixel_buffer->getHeight(), pixel_buffer->getDepth(), pixel_buffer->getFormat(), _buffer);
	_byte_per_pixel = Ogre::PixelUtil::getNumElemBytes(_pixel_box.format);
	_pixel_counts = new int[MAX_ENTITY_COUNT];
	memset(_pixel_counts, 0, MAX_ENTITY_COUNT * sizeof(int));	
	return true;
}

void VisibilityService::stop()
{
	if (!_initialised || !_started)
		return;	
	_started = false;
}

void VisibilityService::pre_update(float elapsed_time)
{
	if (!_started)
		return;
	if (!_created) {
		if (!_create()) {
			stop();
			return;
		}
		_created = true;
	}
	if (_update_state == 1) { //update the buffer
#ifdef DEBUG_CYMO_VISIBILITY_SERVICE
		static Ogre::Timer t2;
		t2.reset();
#endif
		Ogre::Camera *camera = World::instance()->_get_camera();
		_last_inverse_projection_mx = camera->getProjectionMatrix().inverse();
		_last_inverse_view_mx = camera->getViewMatrix(true).inverse();
		_last_view_projection_mx = (camera->getProjectionMatrix() * camera->getViewMatrix(true));
		_rtt->update(false);
		_last_update = 0.0f;
#ifdef DEBUG_CYMO_VISIBILITY_SERVICE
		qDebug() << "[VisibilityService::update] update in " + qNum(t2.getMillisecondsCPU()) + " ms";
#endif
		_update_state = 2; //need swap
	}
}

void VisibilityService::update(float elapsed_time)
{
	if (!_created)
		return;	
	_last_update += elapsed_time;
	if (_update_state == 2) { //wait in order to avoid buffer swapping directly after update
		_update_state = 3; 
		return;
	}
	if (_update_state == 3) { //it's time to swap
#ifdef DEBUG_CYMO_VISIBILITY_SERVICE
		static Ogre::Timer t1;
		t1.reset();
#endif
		_rtt->swapBuffers(false);
		memset(_pixel_counts, 0, MAX_ENTITY_COUNT * sizeof(int));			
		try {
			_rtt->copyContentsToMemory(_pixel_box, Ogre::RenderTarget::FB_FRONT);
			unsigned char *p = _buffer, *p_max = _buffer + _texture->getBuffer()->getSizeInBytes();
			while (p < p_max) {
				const int index = (p[2] << 8) + p[1];
				++_pixel_counts[index];
				p += 4;
			}
			_update_count++;
#ifdef DEBUG_CYMO_VISIBILITY_SERVICE
		qDebug() << "[VisibilityService::update] swap in " + qNum(t1.getMillisecondsCPU()) + " ms";
#endif
		}
		catch(...) {
			qWarning() << "[VisibilityService::update] copyContentsToMemory has crashed";
		}
		_update_state = 0;		
	}	
	if (_last_update < CYMO_VISIBILITY_SERVICE_UPDATE_DELAY) //no need to update
		return;	
	_update_state = 1; //need update
}

void VisibilityService::_clear()
{
	stop();
	if (_rtt) {
		_rtt->removeAllListeners();
		_rtt->removeAllViewports();
	}
	Ogre::TextureManager::getSingleton().remove("visibility_buffer_texture");
	if (_buffer)
		delete [] _buffer;
	if (_pixel_counts)
		delete [] _pixel_counts;
	if (_random_indexes)
		delete [] _random_indexes;
	_max_entity_index = 0;
	_entities.clear();
	_indexes.clear();
	_sub_indexes.clear();
}	

void VisibilityService::track_entity(Ogre::Entity *entity, QSet<Ogre::SubEntity *> filter_sub_entities)
{
	static const float inv_255 = 1.0f / 255.0f, half_inv_255 = inv_255 * 0.5f;
	if (!_started || _indexes.contains(entity))
		return;
	Q_ASSERT_X(_max_entity_index < MAX_ENTITY_COUNT-1, "VisibilityService::track_entity", "max entity reached");
	const int coded_index = _random_indexes[_max_entity_index];
	Q_ASSERT_X(!_entities.contains(coded_index), "VisibilityService::track_entity", "index already in use");
	_entities.insert(coded_index, entity);
	_indexes.insert(entity, coded_index);
	const float r = ((coded_index >> 8) & 0xFF) * inv_255 + half_inv_255;
	const float g = (coded_index & 0xFF) * inv_255 + half_inv_255;
	for (int i = 0; i < entity->getNumSubEntities(); i++) {
		Ogre::SubEntity *sub_entity = entity->getSubEntity(i);				
		if (filter_sub_entities.isEmpty() || filter_sub_entities.contains(sub_entity)) {
			sub_entity->setCustomParameter(0, Ogre::Vector4(r, g, 0, 1));
			_sub_indexes.insert(sub_entity, coded_index);
		}
	}
	_max_entity_index++;
#ifdef DEBUG_CYMO_VISIBILITY_SERVICE	
	static FILE *f = fopen("track.log", "wt");
	fprintf(f, "%03d %04X %.4f %.4f %s\n", _max_entity_index, coded_index, r, g, entity->getName().c_str());
	fflush(f);
#endif	
}

float VisibilityService::get_entity_screen_occupation(Ogre::Entity *entity)
{
	if (!_pixel_counts)
		return 0.0f;	
	const int index = _indexes.value(entity, -1);
	if (index < 0)
		return 0.0f;
	Ogre::Viewport *vp = World::instance()->_get_main_viewport();
	return (float)_pixel_counts[index] / (_buffer_size.width() * _buffer_size.height());
}

int VisibilityService::get_entity_pixel_count(Ogre::Entity *entity)
{
	if (!_pixel_counts)
		return 0;	
	const int index = _indexes.value(entity, -1);
	if (index < 0)
		return 0;
	Ogre::Viewport *vp = World::instance()->_get_main_viewport();
	const float ratio = (float)(vp->getActualWidth() * vp->getActualHeight()) / (_buffer_size.width() * _buffer_size.height());
	return _pixel_counts[index] * ratio;
}

bool VisibilityService::_get_hit_point(int x, int y, VisibilityHitPoint &hit_point)
{		
	const int offset = (y * _pixel_box.rowPitch + x) * _byte_per_pixel;
	if (_buffer[offset] & 0x80) {
		//qDebug() << "[VisibilityService::_get_hit_point] not hit point";
		return false;
	}
	//get entity
	const int index = (_buffer[offset+2] << 8) + _buffer[offset+1];
	const float z = ((_buffer[offset] << 8) + _buffer[offset+3]) * CYMO_VISIBILITY_DISTANCE_MAX / 32767.0f;
	hit_point.entity = _entities.value(index, NULL);		
	//compute distance to camera position
	const float nx = (2.0f * (float)x / _buffer_size.width()) - 1.0f;
	const float ny = 1.0f - (2.0f * (float)y / _buffer_size.height());
	//back to view space
	Ogre::Vector3 ray_origin = _last_inverse_projection_mx * Ogre::Vector3(nx, ny, -1.0f);
	Ogre::Vector3 ray_target = _last_inverse_projection_mx * Ogre::Vector3(nx, ny, -0.0f);
	Ogre::Vector3 ray_direction = ray_target - ray_origin;
	ray_direction.normalise();
	hit_point.distance = (-ray_origin.z - z) / ray_direction.z;
	//back to world space
	ray_origin = _last_inverse_view_mx * ray_origin;
	ray_target = _last_inverse_view_mx * ray_target;
	ray_direction = ray_target - ray_origin;
	ray_direction.normalise();
	//compute hit point
	hit_point.origin = ray_origin;
	hit_point.position = ray_origin + ray_direction * hit_point.distance;
#ifdef DEBUG_CYMO_VISIBILITY_SERVICE
	if (hit_point.entity)
		qDebug() << "[VisibilityService::_get_hit_point] " + qNum(x) + ", " + qNum(y) + ": " + qNum(index) + ", " + QString::fromStdString(hit_point.entity->getName());
	else
		qDebug() << "[VisibilityService::_get_hit_point] " + qNum(x) + ", " + qNum(y) + ": " + qNum(index) + ", no entity";
#endif
	return true;
}

VisibilityHitPoint VisibilityService::get_hit_point(QPoint screen_point, bool approximate_normal)
{
	VisibilityHitPoint hit_point;
	if (!_buffer)
		return hit_point;
	Ogre::Viewport *vp = World::instance()->_get_main_viewport();
	const float rx = (screen_point.x() + 0.5f) / vp->getActualWidth();
	const float ry = (screen_point.y() + 0.5f) / vp->getActualHeight();
	if (rx >= 0 && rx < 1 && ry >= 0 && ry < 1) {
		const int x = rx * _buffer_size.width();
		const int y = ry * _buffer_size.height();
		if (!_get_hit_point(x, y, hit_point))
			return hit_point;		
		static bool last_on_ground = false;
		if (!hit_point.entity) { //check if it is on ground			
			Ogre::Vector3 point_on_ground = World::instance()->ground_service()->clamp_to_ground(hit_point.position);						
			hit_point.ground = fabs(hit_point.position.y - point_on_ground.y) < CYMO_VISIBILITY_MAX_GROUND_DISTANCE;			
			if (last_on_ground != hit_point.ground) {
				qDebug() << "[VisibilityService::get_hit_point] on virtual ground " + qNum(hit_point.ground);
				qDebug() << "[VisibilityService::get_hit_point] screen " + qNum(hit_point.position.x) + ", " + qNum(hit_point.position.y) + ", " + qNum(hit_point.position.z);
				qDebug() << "[VisibilityService::get_hit_point] ground " + qNum(point_on_ground.x) + ", " + qNum(point_on_ground.y) + ", " + qNum(point_on_ground.z);
				last_on_ground = hit_point.ground;
			}
		}
		else {
			hit_point.ground = World::instance()->ground_service()->is_ground(hit_point.entity);
			if (last_on_ground != hit_point.ground) {
				qDebug() << "[VisibilityService::get_hit_point] on entity ground " + qNum(hit_point.ground);
				qDebug() << "[VisibilityService::get_hit_point] screen " + qNum(hit_point.position.x) + ", " + qNum(hit_point.position.y) + ", " + qNum(hit_point.position.z);
				last_on_ground = hit_point.ground;
			}
		}
		if (approximate_normal) {
			if (hit_point.ground)
				hit_point.normal = Ogre::Vector3::UNIT_Y;
			else {
				VisibilityHitPoint neighbor_hit_point;
				Ogre::Vector3 dirs[8];
				int dir_count = 0;
				//counter clockwise neighbors
				const int is[8] = {-1,  0,  1,  1,  1,  0, -1, -1};
				const int js[8] = {-1, -1, -1,  0,  1, -1,  1,  0};
				for (int k = 0; k < 8; k++) {
					const int nx = x + 3 * is[k];
					const int ny = y - 3 * js[k];
					if (nx >= 0 && nx < _buffer_size.width() && 
						ny >= 0 && ny < _buffer_size.height()) {
						if (_get_hit_point(nx, ny, neighbor_hit_point) && neighbor_hit_point.entity == hit_point.entity) {
							Ogre::Vector3 d = neighbor_hit_point.position - hit_point.position;
							if (d.normalise() > 0.00001f)
								dirs[dir_count++] = d;
						}
					}
				}
				if (dir_count < 2)
					hit_point.normal = Ogre::Vector3::UNIT_Y;
				else {
					hit_point.normal = Ogre::Vector3::ZERO;
					for (int k = 0; k < dir_count; k++)
						hit_point.normal += dirs[k].crossProduct(dirs[(k+1)%dir_count]);
					hit_point.normal /= dir_count;
					hit_point.normal.normalise();
					if (hit_point.entity == _last_hit_point.entity && (hit_point.position - _last_hit_point.position).squaredLength() < 0.01f) {
						hit_point.normal = 0.95f * _last_hit_point.normal + 0.05f * hit_point.normal;
						hit_point.normal.normalise();
					}
				}
			}
			_last_hit_point = hit_point;
		}
	}
	return hit_point;
}

Ogre::Entity *VisibilityService::pick(QPoint screen_point, int search_radius)
{
	if (!_started)
		return NULL;
	Ogre::Viewport *vp = World::instance()->_get_main_viewport();
	const int x = screen_point.x() * _buffer_size.width() / vp->getActualWidth();
	const int y = screen_point.y() * _buffer_size.height() / vp->getActualHeight();	
	for (int d = 0; d < search_radius; d++) { //distance to the pixel center
		//look all neighbors at distance d
		for (int j = -d; j <= d; j++) { 
			for (int i = -d; i <= d; i++) {
				if (abs(i) < d && abs(j) < d)
					continue;
				//qDebug() << "[VisibilityService::pick] look at pixel " + qNum(i) + ", " + qNum(j);
				const int sx = x + i, sy = y + j;
				if (sx >= 0 && sx < _buffer_size.width() && sy >= 0 && sy < _buffer_size.height()) {
					const int offset = (sy * _pixel_box.rowPitch + sx) * _byte_per_pixel;
					if (_buffer[offset] & 0x80)
						return NULL;
					const int index = (_buffer[offset+2] << 8) + _buffer[offset+1];
					Ogre::Entity *entity = _entities.value(index, NULL);
					if (entity) {
						//qDebug() << "[VisibilityService::pick] entity found  " + QString::fromStdString(entity->getName());
						return entity;
					}
				}
			}
		}
	}
	return NULL;
}

void VisibilityService::untrack_entity(Ogre::Entity *entity)
{
	if (!_started)
		return;
	_indexes.remove(entity);
	for (int i = 0; i < entity->getNumSubEntities(); i++) {
		Ogre::SubEntity *sub_entity = entity->getSubEntity(i);
		_sub_indexes.remove(sub_entity);
	}
	if (_indexes.isEmpty()) //reset index if all entities are removed
		_max_entity_index = 0;
}

void VisibilityService::preRenderTargetUpdate(const Ogre::RenderTargetEvent& evt)
{
	Ogre::MaterialManager::getSingleton().addListener(this);
	World::instance()->_hide_overlays();
	_previous_environment_visibility = World::instance()->environment()->set_visibility(ET_TERRAIN);
	_to_show_objects.clear();
	for (QSet<Ogre::MovableObject *>::iterator it = _hidden_objects.begin(); it != _hidden_objects.end(); ++it)
		if ((*it)->isVisible()) {
			(*it)->setVisible(false);
			_to_show_objects.append(*it);
		}
	
}
      
void VisibilityService::postRenderTargetUpdate(const Ogre::RenderTargetEvent& evt)
{
	Ogre::MaterialManager::getSingleton().removeListener(this);
	World::instance()->_show_overlays();
	World::instance()->environment()->set_visibility(_previous_environment_visibility);
	for (int i = 0; i < _to_show_objects.size(); i++)
		_to_show_objects[i]->setVisible(true);
}

Ogre::Technique* VisibilityService::handleSchemeNotFound(unsigned short schemeIndex, 
														 const Ogre::String& schemeName, 
														 Ogre::Material* originalMaterial, 
														 unsigned short lodIndex, 
														 const Ogre::Renderable* rend)
{
	if (rend) {
		Ogre::Renderable* no_const_renderable = const_cast<Ogre::Renderable *>(rend);
		const int index = _sub_indexes.value(static_cast<Ogre::SubEntity *>(no_const_renderable), 0xFFFFFFFF);
		if (index == 0xFFFFFFFF) {			
			if (originalMaterial && originalMaterial->isTransparent())
				no_const_renderable->setCustomParameter(0, Ogre::Vector4(1, 1, 1, 0));
			else
				no_const_renderable->setCustomParameter(0, Ogre::Vector4(1, 1, 1, 1));
			return _technique_show;
		}
		return _technique_show;
	}
	return _technique_hide;
}

int VisibilityService::get_update_count()
{
	return _update_count;
}

void VisibilityService::hide_object(Ogre::MovableObject *object)
{
	if (!_started)
		return;
	_hidden_objects.insert(object);
}

void VisibilityService::show_object(Ogre::MovableObject *object)
{
	if (!_started)
		return;
	_hidden_objects.remove(object);
}

float VisibilityService::get_buffer_error()
{
	if (!_created)
		return FLT_MAX;
	Ogre::Camera *camera = World::instance()->_get_camera();
	Ogre::Matrix4 vp_mx = camera->getProjectionMatrix() * camera->getViewMatrix(true);
	float sum_error2 = 0.0f;
	for (int j = 0; j < 4; j++) { //compare current and last view/projection matrices
		for (int i = 0; i < 4; i++) {
			const float error = vp_mx[j][i] - _last_view_projection_mx[j][i];
			sum_error2 += error * error;
		}
	}
	return sqrt(sum_error2 * 0.0625); //sqrt(e2/16)
}