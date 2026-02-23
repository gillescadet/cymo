//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
#include "OgreEntity.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_screen_service.h"

#include "cymo_archive.h"
#include "cymo_archive_manager.h"
#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_clip_screen.h"
#include "cymo_diapo_screen.h"
#include "cymo_event.h"
#include "cymo_event_manager.h"
#include "cymo_ground_service_interface.h"
#include "cymo_icon.h"
#include "cymo_icon_manager.h"
#include "cymo_job_scheduler.h"
#include "cymo_media_manager.h"
#include "cymo_navigation.h"
#include "cymo_net_service_interface.h"
#include "cymo_node_template_manager.h"
#include "cymo_screen.h"
#include "cymo_system.h"
#include "cymo_title_screen.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_web_screen.h"
#include "cymo_widget_screen.h"
#include "cymo_world.h"
#include "cymo_world_ui.h"
#include "cymo_zone.h"
#include "cymo_zone_manager.h"

#include <QCoreApplication>
#include <QDomDocument>
#include <QFile>
#include <QStringList>
#include <QtDebug>
#include <QSize>
#include <QUrl>

#define CYMO_SCREEN_SERVICE_WAKE_UP_TIME						2000
#define CYMO_SCREEN_SERVICE_MAX_SCREEN_DISTANCE_INACTIVITY		20
#define CYMO_SCREEN_SERVICE_MIN_AUDIO_DISTANCE_ATTENUATION		3
#define CYMO_SCREEN_SERVICE_MAX_TIME_INACTIVITY					(5 * 1000)
#define CYMO_SCREEN_SERVICE_PIXEL_COUNT_OVERDRAW_RATIO			2
#define CYMO_SCREEN_SERVICE_FADE_SPEED							1
#define CYMO_SCREEN_SERVICE_SHOW_ICON_DURATION					15
#define CYMO_SCREEN_SERVICE_CHECK_SOUND_PRECEPTION_TIME			0.25f
#define CYMO_SCREEN_SERVICE_CHECK_SOUND_PRECEPTION_ATTENUATION	0.1f
#define CYMO_SCREEN_SERVICE_NOTE_ICON_DISTANCE					0.75f

//#define CYMO_SCREEN_HIDE_ICON_IF_NOT_INFO_MODE

namespace CYMO
{
	
	//ScreenItemType
	enum ScreenItemType
	{
		SIT_CLIP,
		SIT_DIAPO,
		SIT_TITLE,
		SIT_WEB,
		SIT_WIDGET
	};

	//ScreenFadeType
	enum ScreenFadeType
	{
		SFT_NONE,
		SFT_IN,
		SFT_OUT
	};

	//ScreenItem
	class ScreenItem : public IconListener, public ZoneHandler
	{
	public:
		ScreenItem(
			ScreenService *a_service, 
			Screen *a_screen, 
			AdaptativeMediaLayer *a_media_layer, 
			ScreenItemType a_type, 
			bool a_manual, 
			bool a_billboard, 
			bool a_focusable);  
		virtual ~ScreenItem();

	public: //overriden from IconListener
		void on_click(Icon *icon);

	public: //overriden from ZoneHandler
		QString get_description();
		QString get_long_description();

	public:		
		void begin_audio_tuning();
		void end_audio_tuning();
		void fade_in();
		void fade_out();
		void update_volume(float delta_time, float attenuation);
		void set_sound_icon_state(bool active);
	
	public:
		ScreenService *service;
		AdaptativeMediaLayer *media_layer;
		Screen *screen;
		ScreenItemType type;
		bool playing;
		int pixel_count;
		int image_level;
		int image_weight;
		int must_sleep_time;
		Icon *note_icon;
		bool manual;
		ScreenFadeType fade_type;
		float fade_value;
		bool muted;
		bool billboard;
#ifdef CYMO_SCREEN_HIDE_ICON_IF_NOT_INFO_MODE
		float _info_time;
#endif
		float _sound_perception_time;
		bool _sound_occlusion;
	};

	//ScreenServiceWrapper
	class ScreenServiceWrapper : public ScreenServiceInterface
	{
	public:
		ScreenServiceWrapper(AsynchronousMethodQueue *queue, ScreenService *service) : ami(queue, service) {}

	private: //overriden from ScreenServiceInterface	
		Screen *create_media_screen(QString name, QString entity_name, QString ressource, bool manual)
		{
			return ami.invoke(&ScreenServiceInterface::create_media_screen, name, entity_name, ressource, manual);
		}

		TitleScreen *create_title_screen(QString name, QString entity_name, QSize size, bool billboard = true, QString custom_material = "title_screen")
		{
			return ami.invoke(&ScreenServiceInterface::create_title_screen, name, entity_name, size, billboard, custom_material);
		}

		WidgetScreen *create_widget_screen(QString name, QString entity_name, QSize size, bool focusable)
		{
			return ami.invoke(&ScreenServiceInterface::create_widget_screen, name, entity_name, size, focusable);
		}
		
		void destroy_screen(QString name)
		{
			ami.invoke(&ScreenServiceInterface::destroy_screen, name);
		}

		int get_new_image_level(QString name)
		{
			return ami.invoke(&ScreenServiceInterface::get_new_image_level, name);
		}

		int get_new_sound_level(QString name)
		{
			return ami.invoke(&ScreenServiceInterface::get_new_sound_level, name);
		}
		
		Screen *get_screen_by_name(QString name)
		{
			return ami.invoke(&ScreenServiceInterface::get_screen_by_name, name);
		}

		Screen *get_screen_by_index(int index)
		{
			return ami.invoke(&ScreenServiceInterface::get_screen_by_index, index);
		}
		
		int get_screen_count()
		{
			return ami.invoke(&ScreenServiceInterface::get_screen_count);
		}

		bool load_from_file(QString file_name)
		{
			return ami.invoke(&ScreenServiceInterface::load_from_file, file_name);
		}

		int get_max_weight()
		{
			return ami.invoke(&ScreenServiceInterface::get_max_weight);
		}

		void set_max_weight(int max_weight)
		{
			ami.invoke(&ScreenServiceInterface::set_max_weight, max_weight);
		}
		
		bool get_show_grid()
		{
			return ami.invoke(&ScreenServiceInterface::get_show_grid);
		}
		
		void set_show_grid(bool show_grid)
		{
			ami.invoke(&ScreenServiceInterface::set_show_grid, show_grid);
		}

	private:
		AsynchronousMethodInvoker<ScreenServiceInterface> ami;
	};

}

using namespace CYMO;

//ScreenItem

ScreenItem::ScreenItem(ScreenService *a_service, 
					   Screen *a_screen, 
					   AdaptativeMediaLayer *a_media_layer, 
					   ScreenItemType a_type, 
					   bool a_manual, 
					   bool a_billboard, 
					   bool a_focusable) : 		  
service(a_service),
screen(a_screen), 
media_layer(a_media_layer), 
type(a_type), 
playing(false), 
pixel_count(0), 
image_level(0),
image_weight(0),
must_sleep_time(0),
note_icon(NULL),
manual(a_manual),
fade_type(SFT_NONE),
fade_value(0),
muted(true),
billboard(a_billboard),
#ifdef CYMO_SCREEN_HIDE_ICON_IF_NOT_INFO_MODE
_info_time(-1),
#endif
_sound_perception_time(0),
_sound_occlusion(true)
{
	World::instance()->_add_event_handler(screen->entity(), screen, a_focusable);
	World::instance()->visibility_service()->track_entity(screen->entity());	
	if (type == SIT_DIAPO) {
		const QString zone_name = "zone_" + screen->name();
		ZoneManager::instance()->add_entity(zone_name, screen->entity());
		ZoneManager::instance()->get_zone_by_name(zone_name)->set_handler(this);
	}
}

ScreenItem::~ScreenItem() 
{ 
	if (note_icon) {
		Ogre::SceneNode *attach_node = note_icon->get_attached_node();
		IconManager::instance()->destroy_icon(note_icon->icon_name());
		World::instance()->_get_scene_manager()->destroySceneNode(attach_node);		
	}
	delete screen; 
}

void ScreenItem::end_audio_tuning()
{	
	fade_type = SFT_NONE;
	fade_value = 0.0f;
	muted = true;
	if (type == SIT_DIAPO)
		static_cast<DiapoScreen *>(screen)->volume(0.0f);
	if (manual) {
		note_icon->hide();
		set_sound_icon_state(false);
	}
}

void ScreenItem::begin_audio_tuning()
{	
	fade_type = SFT_NONE;
	fade_value = 0.0f;
	_sound_occlusion = true;
	muted = true;
	if (type == SIT_DIAPO)
		static_cast<DiapoScreen *>(screen)->volume(0.0f);
	if (manual) {
		if (!note_icon) {
			Ogre::SceneNode *icon_node = NodeTemplateManager::instance()->apply_template("icon_sound", "_" + screen->name());
			Q_ASSERT_X(icon_node, "ScreenItem::begin_audio_tuning", "no node template");
			note_icon = IconManager::instance()->create_icon(QString::fromStdString(icon_node->getName()), "top", false, icon_node);			
			note_icon->set_height(0.5f);
			note_icon->set_max_scale(2.0f);
			Ogre::SceneNode *note_node = World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();
			note_node->setPosition(screen->entity()->getParentSceneNode()->_getDerivedPosition());			
			note_node->setOrientation(screen->entity()->getParentSceneNode()->_getDerivedOrientation());			
			note_icon->attach_to(note_node, Ogre::Vector3(0, 0, CYMO_SCREEN_SERVICE_NOTE_ICON_DISTANCE));
			note_icon->add_listener(this);
		}
#ifndef CYMO_SCREEN_HIDE_ICON_IF_NOT_INFO_MODE
		note_icon->show();
#endif
		set_sound_icon_state(false);
	} 
	else if (!service->_is_there_one_audio_manual_playing())
		fade_in();
}

void ScreenItem::fade_in()
{
	if (note_icon)	
		set_sound_icon_state(true);
	fade_type = SFT_IN;
	if (fade_value < 1)
		fade_type = SFT_IN;
	muted = false;
	_sound_occlusion = true;
	_sound_perception_time = 0;
}

void ScreenItem::fade_out()
{
	if (note_icon)
		set_sound_icon_state(false);
	if (fade_value > 0)
		fade_type = SFT_OUT;
	muted = true;
	_sound_occlusion = true;
}

void ScreenItem::update_volume(float delta_time, float attenuation)
{	
#ifdef CYMO_SCREEN_HIDE_ICON_IF_NOT_INFO_MODE
	if (playing && note_icon) {
		if (_info_time >= 0) {
			_info_time += delta_time;
			if (_info_time < CYMO_SCREEN_SERVICE_SHOW_ICON_DURATION) {
				note_icon->show();
				note_icon->update(delta_time);
			}
			else			
				_info_time = -1;
		}
		else
			note_icon->hide();		
	}
#else
	if (playing && note_icon)
		note_icon->update(delta_time);
#endif
	if (fade_type == SFT_IN) {
		fade_value += delta_time * CYMO_SCREEN_SERVICE_FADE_SPEED;
		if (fade_value >= 1) {
			fade_value = 1;
			fade_type = SFT_NONE;
		}		
	}
	else if (fade_type == SFT_OUT) {
		fade_value -= delta_time * CYMO_SCREEN_SERVICE_FADE_SPEED;
		if (fade_value < 0) {
			fade_value = 0;
			fade_type = SFT_NONE;
		}		
	}
	if (type == SIT_DIAPO) {
		float volume = attenuation * fade_value;
#if 0 //need to launch a few indirect rays
		_sound_perception_time -= delta_time;
		if (volume > 0.001f && _sound_perception_time <= 0.0f) {
			_sound_perception_time = CYMO_SCREEN_SERVICE_CHECK_SOUND_PRECEPTION_TIME;
			if (!pixel_count) { //check potential visibility
				const Ogre::Vector3 camera_position = World::instance()->_get_camera()->getRealPosition();
				const Ogre::Vector3 screen_position = screen->entity()->getWorldBoundingBox().getCenter();
				Navigation *eye_navigation = World::instance()->ground_service()->get_navigation_by_point("eye", camera_position);
				_sound_occlusion = eye_navigation && eye_navigation->get_hit_point(camera_position, screen_position, NULL) < 1.0f;					
			}
			else
				_sound_occlusion = false;
		}
		if (_sound_occlusion)
			volume *= CYMO_SCREEN_SERVICE_CHECK_SOUND_PRECEPTION_ATTENUATION;
#endif
		static_cast<DiapoScreen *>(screen)->volume(volume);
	}
}

void ScreenItem::set_sound_icon_state(bool active)
{
	if (!note_icon)
		return;
	if (active) {		
		note_icon->set_title("Couper le son", Ogre::Vector3::Vector3(0, 0, CYMO_SCREEN_SERVICE_NOTE_ICON_DISTANCE), 0.5, false);		
		note_icon->set_state(4);
		
	}
	else {						
		note_icon->set_title("Mettre le son", Ogre::Vector3::Vector3(0, 0, CYMO_SCREEN_SERVICE_NOTE_ICON_DISTANCE), 0.5, false);		
		note_icon->set_state(0);	
	}
}

void ScreenItem::on_click(Icon *icon)
{
	qDebug() << "[ScreenItem::on_click] click on icon " + icon->icon_name();
	if (type == SIT_DIAPO) {
#ifdef CYMO_SCREEN_HIDE_ICON_IF_NOT_INFO_MODE
		_info_time = 0;
#endif
		const bool sound_enable = icon->get_state() < 2;
		service->_do_fade(this, sound_enable);			
		set_sound_icon_state(sound_enable);
	}
}

QString ScreenItem::get_description()
{	
#ifdef CYMO_SCREEN_HIDE_ICON_IF_NOT_INFO_MODE
	_info_time = 0;
#endif
	return static_cast<DiapoScreen *>(screen)->get_title();
}

QString ScreenItem::get_long_description()
{	
#ifdef CYMO_SCREEN_HIDE_ICON_IF_NOT_INFO_MODE
	_info_time = 0;
#endif
	return static_cast<DiapoScreen *>(screen)->get_title();
}

//ScreenService

ScreenService::ScreenService(const QString &name) : Service(name),
#ifdef DEBUG_CYMO_SCREEN_SERVICE_STATS
_stat_widget_created(false),
_update_count(0),
#endif
_initialised(false),
_started(false),
_last_visibility_update_count(0),
_last_update(0.0f),
_max_weight(800),
_remaining_weight(-1),
_relative_tolerance(0.1f),
_show_grid(false),
_streamer_is_connected(false)
{
	_wrapper = new ScreenServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

ScreenService::~ScreenService()
{
	_clear();
	delete _wrapper;
}

QStringList ScreenService::accepted_events()
{
	return QStringList("hide_widget");
}

void ScreenService::event(Event *event)
{
	if (event->type() == EventManager::instance()->get_type("hide_widget")) {
		ScreenItem *item = _screens.value(event->params().value("widget"));
		if (item)
			item->screen->hide();
	}
}

void ScreenService::get_statistics(KeyValueList &stats)
{
	//TODO
}

bool ScreenService::initialise(const KeyValueList &params)
{
	if (_started)
		return false;	
	_initialised = true;
	return _initialised;
}

bool ScreenService::is_started() const
{
	return _started;
}

ScreenServiceInterface *ScreenService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void ScreenService::start()
{
	if (!_initialised || _started)
		return;	
	_started = true;
}

void ScreenService::stop()
{
	if (!_initialised || !_started)
		return;	
	_started = false;
}

static bool compare_item(const ScreenItem *item1, const ScreenItem *item2)
{
	return item1->pixel_count > item2->pixel_count;
}

int ScreenService::_cascaded_adaptation(int remaining_weight, QList<ScreenItem *>::iterator it, QList<ScreenItem *>::iterator end, bool last_try, float previous_quality, bool just_check)
{
	ScreenItem *item = *it;
	AdaptativeMediaLayer *media_layer = item->media_layer;
	AdaptativeSoundInterface *asi = media_layer->get_adaptative_sound_interface();
	if (asi && asi->get_sound_level_count()) { //add audio usage
		int level_index = asi->get_sound_level();
		if (level_index >= 0) { //use this level without negociation
			remaining_weight -= asi->get_sound_level_weight(level_index);
			if (remaining_weight < 0)
				return -1; //not a valid configuration
		}
	}
	AdaptativeImageInterface *aii = media_layer->get_adaptative_image_interface();
	if (aii && aii->get_image_level_count()) { //adapt image usage
		int level_max = aii->get_image_level_count()-1; //find the best level: begin with highest possibility
		if (item->pixel_count == 0) //clamp to min level if not visible
			level_max = 0;
		for (int level = level_max; level >= 0; --level) { //find the best level: begin with highest possibility
			const QSize ls = aii->get_image_level_size(level);
			const int level_size = ls.width() * ls.height();
			const int level_weight = aii->get_image_level_weight(level);			
			if (level > 0 && level_size > item->pixel_count * CYMO_SCREEN_SERVICE_PIXEL_COUNT_OVERDRAW_RATIO) //too high resolution
				continue;
			if (remaining_weight - level_weight < 0) //too big data
				continue;
			const float current_quality = (float)level_size / item->pixel_count;
			if (!last_try && current_quality * 1.5f < previous_quality) //check equity			
				continue;
			int new_remaining_weight;
			if (it+1 == end) //last one: ok
				new_remaining_weight = remaining_weight - level_weight;
			else //fix this level and check next screens
				new_remaining_weight = _cascaded_adaptation(remaining_weight - level_weight, it+1, end, level == 0, current_quality); 
			if (new_remaining_weight < 0) //not a valid configuration: try with a smaller level
				continue;
			if (!just_check) {
				aii->select_image_level(level);
				if (item->image_level != level)
					qDebug() << "Screen " + item->screen->name() + " switch to image level " + qNum(level);
			}
			item->image_level = level;
			item->image_weight = level_weight;
			return new_remaining_weight;
		}
		//can not perform this screen: not a valid configuration
		return -1;
	}
	if (it+1 == end) //last one: ok
		return remaining_weight;
	return _cascaded_adaptation(remaining_weight, it+1, end, true, previous_quality); 
}

void ScreenService::_update_diapo(ScreenItem *screen_item, float elapsed_time)
{	
	DiapoScreen *diapo = static_cast<DiapoScreen *>(screen_item->screen);
	if (_streamer_is_connected) {				
		const Ogre::Vector3 screen_center = diapo->entity()->getWorldBoundingBox().getCenter();
		const Ogre::Vector3 camera_position = World::instance()->_get_camera()->getRealPosition();
		const float distance_to_camera = (screen_center - camera_position).length();
		const bool inactivity_detected = distance_to_camera > CYMO_SCREEN_SERVICE_MAX_SCREEN_DISTANCE_INACTIVITY && !screen_item->pixel_count;
		if (screen_item->playing) { //it's time to sleep ?
			if (inactivity_detected) {
				if (screen_item->must_sleep_time == 0.0f)
					qDebug() << "[ScreenService::update] shutdown diapo " + diapo->name() + " in " + qNum(CYMO_SCREEN_SERVICE_MAX_TIME_INACTIVITY) + " ms";
				screen_item->must_sleep_time += 1000 * elapsed_time;
				if (screen_item->must_sleep_time > CYMO_SCREEN_SERVICE_MAX_TIME_INACTIVITY) { //shutdown
					diapo->stop();			
					screen_item->playing = false;						
					screen_item->must_sleep_time = 0.0f;
					if (diapo->has_audio())
						screen_item->end_audio_tuning();
					qDebug() << "[ScreenService::update] shutdown diapo " + diapo->name() + " immediatly";
				}
			}
			else {
				if (screen_item->must_sleep_time > 0.0f)
					qDebug() << "[ScreenService::update] shutdown diapo " + diapo->name() + " aborted";
				screen_item->must_sleep_time = 0.0f;
			}
			if (diapo->has_audio()) {
				const float volume_att = 
					(CYMO_SCREEN_SERVICE_MAX_SCREEN_DISTANCE_INACTIVITY - distance_to_camera) / 
					(CYMO_SCREEN_SERVICE_MAX_SCREEN_DISTANCE_INACTIVITY + distance_to_camera - 2 * CYMO_SCREEN_SERVICE_MIN_AUDIO_DISTANCE_ATTENUATION);
				screen_item->update_volume(elapsed_time, volume_att);
			}
		}
		else if (diapo->is_ready() && !inactivity_detected) { //it's time to wake up ?				
			if (diapo->has_audio())
				screen_item->begin_audio_tuning();
			const int global_time = _global_time();
			diapo->set_position((global_time + CYMO_SCREEN_SERVICE_WAKE_UP_TIME) * 0.001f);
			diapo->play();					
			screen_item->playing = true;
			qDebug() << "[ScreenService::update] wake up diapo " + diapo->name() + 
				" at " + qNum(global_time + CYMO_SCREEN_SERVICE_WAKE_UP_TIME) + " ms in " + qNum(CYMO_SCREEN_SERVICE_WAKE_UP_TIME) + " ms";
		}
		if (diapo->get_position() * 1000 > _global_time())
			diapo->update(0.0f);
		else
			diapo->update(elapsed_time);
	}
	else if (screen_item->playing) {
		diapo->stop();			
		screen_item->playing = false;						
		screen_item->must_sleep_time = 0.0f;
		qDebug() << "[ScreenService::update] shutdown diapo " + diapo->name() + " immediatly";
	}
}

void ScreenService::_adapt_resolution()
{
	_streamer_is_connected = World::instance()->get_connection_type() == "local" || World::instance()->net()->is_connected("streamer");
	//descending sort by pixel count
	_sorted_list.clear();
	for (int i = 0; i < _items.size(); i++)
		if (_items[i]->playing)
			_sorted_list.append(_items[i]);	
	if (_sorted_list.size()) {
		qSort(_sorted_list.begin(), _sorted_list.end(), compare_item);
		//adapt
		_remaining_weight = _cascaded_adaptation(_max_weight, _sorted_list.begin(), _sorted_list.end(), true);
		if (_remaining_weight < 0)
			qDebug() << "[ScreenService::_adapt] unable to adapt all screens";
	}
}

void ScreenService::update(float elapsed_time)
{
	if (!_started)
		return;	
	const Ogre::Camera *camera = World::instance()->_get_camera();
	if (!camera)
		return;
#ifdef DEBUG_CYMO_SCREEN_SERVICE_STATS
	_update_count++;
#endif
	_last_update += elapsed_time;	
	const Ogre::Vector3 camera_position = World::instance()->_get_camera()->getRealPosition();
	//update
	const int visibility_update_count = World::instance()->visibility_service()->get_update_count();
	const bool visibility_change = _last_visibility_update_count != visibility_update_count;
	_last_visibility_update_count = visibility_update_count;
	for (int i = 0; i < _items.size(); i++) {
		ScreenItem *screen_item = _items[i];
		Screen *screen = screen_item->screen;
		if (screen_item->type == SIT_DIAPO)
			_update_diapo(screen_item, elapsed_time);
		else
			screen->update(elapsed_time);
		if (screen_item->billboard) { //face the camera 
			Ogre::SceneNode *node = screen->entity()->getParentSceneNode();
			if (node) {
				Ogre::Vector3 dir = camera_position - node->_getDerivedPosition();
				dir.y = 0;
				node->setFixedYawAxis(true);
				node->setDirection(dir, Ogre::Node::TS_WORLD, Ogre::Vector3::NEGATIVE_UNIT_Z);
			}
		}
		if (visibility_change) {
			const int previous_pixel_count = screen_item->pixel_count;
			screen_item->pixel_count = World::instance()->visibility_service()->get_entity_pixel_count(screen->entity());
			screen->set_property("pixel_count", qNum(screen_item->pixel_count));
		}
	}
	//adapt resolution
	if (_last_update >= 0.5f && !_items.isEmpty()) {
		_adapt_resolution();
		//stats
#ifdef DEBUG_CYMO_SCREEN_SERVICE_STATS
		JobSchedulerStats stats;
		MediaManager::instance()->get_scheduler_stats(stats);
		KeyValueList stat_list;
		stat_list.insert("change_job_count", qNum(stats.change_job_count));
		stat_list.insert("get_next_job_count", qNum(stats.get_next_job_count));
		stat_list.insert("job_to_process_count", qNum(stats.job_to_process_count));
		stat_list.insert("release_job_count", qNum(stats.release_job_count));
		stat_list.insert("scheduled_job_count", qNum(stats.scheduled_job_count));
		stat_list.insert("thread_count", qNum(stats.thread_count));
		stat_list.insert("time_idled", qNum(stats.time_idled));
		stat_list.insert("_update_count", qNum(_update_count));
		stat_list.insert("_remaining_weight", qNum(_remaining_weight));
		stat_list.insert("_max_weight", qNum(_max_weight));
		if (!_stat_widget_created) {
			WorldUI::instance()->create_widget("scheduler_stats", KeyValueList("class", "Stats"));
			_stat_widget_created = true;
		}
		WorldUI::instance()->active_widget("scheduler_stats", "set", stat_list);
#endif
		_last_update = 0.0f;
	}
}

void ScreenService::_clear()
{
	stop();
	for (int i = 0; i < _items.size(); i++)
		delete _items[i];
	_items.clear();
	_screens.clear();
}	

TitleScreen *ScreenService::create_title_screen(QString name, QString entity_name, QSize size, bool billboard, QString custom_material)
{
	if (!_started)
		return NULL;
	if (_screens.contains(name)) { //check name
		qWarning() << "[ScreenService::create_screen] screen " + name + " is already defined";
		return NULL;
	}
	Ogre::SceneManager *scene_manager = World::instance()->_get_scene_manager();
	if (!scene_manager->hasEntity(entity_name.toStdString())) { //check_entity
		qWarning() << "[ScreenService::create_screen] entity " + entity_name + " does not exist";
		return NULL;
	}
	Ogre::Entity *entity = scene_manager->getEntity(entity_name.toStdString());
	TitleScreen *screen = new TitleScreen(name, entity, size, custom_material);
	ScreenItem *screen_item = new ScreenItem(this, screen, NULL, SIT_TITLE, true, billboard, false);
	_screens.insert(name, screen_item);
	_items.append(screen_item);
	//compute aabb box
	screen->entity()->getWorldBoundingBox(true);
	return screen;
}

WidgetScreen *ScreenService::create_widget_screen(QString name, QString entity_name, QSize size, bool focusable)
{
	if (!_started)
		return NULL;
	if (_screens.contains(name)) { //check name
		qWarning() << "[ScreenService::create_screen] screen " + name + " is already defined";
		return NULL;
	}
	Ogre::SceneManager *scene_manager = World::instance()->_get_scene_manager();
	if (!scene_manager->hasEntity(entity_name.toStdString())) { //check_entity
		qWarning() << "[ScreenService::create_screen] entity " + entity_name + " does not exist";
		return NULL;
	}
	Ogre::Entity *entity = scene_manager->getEntity(entity_name.toStdString());
	WidgetScreen *screen = new WidgetScreen(name, entity, size);
	ScreenItem *screen_item = new ScreenItem(this, screen, NULL, SIT_WIDGET, true, false, focusable);
	_screens.insert(name, screen_item);
	_items.append(screen_item);
	//compute aabb box
	screen->entity()->getWorldBoundingBox(true);
	return screen;
}

Screen *ScreenService::create_media_screen(QString name, QString entity_name, QString ressource, bool manual)
{
	if (!_started)
		return NULL;
	if (_screens.contains(name)) { //check name
		qWarning() << "[ScreenService::create_screen] screen " + name + " is already defined";
		return NULL;
	}
	Ogre::SceneManager *scene_manager = World::instance()->_get_scene_manager();
	if (!scene_manager->hasEntity(entity_name.toStdString())) { //check_entity
		qWarning() << "[ScreenService::create_screen] entity " + entity_name + " does not exist";
		return NULL;
	}
	Ogre::Entity *entity = scene_manager->getEntity(entity_name.toStdString());
	Archive *archive = ArchiveManager::instance()->get_archive_by_name(ressource);
	if (!archive) { //check ressource
		qWarning() << "[ScreenService::create_screen] ressource " + ressource + " does not exist";
		return NULL;
	}
	//create the screen
	Screen *screen = NULL;
	ScreenItem *screen_item;
	if (archive->type() == "Clip") {
		ClipScreen *clip = new ClipScreen(name, entity, 2.0f, archive);
		screen = clip;
		screen_item = new ScreenItem(this, clip, clip, SIT_CLIP, manual, false, false);
	}
	else if (archive->type() == "Diapo") {
		DiapoScreen *diapo = new DiapoScreen(name, entity, archive);
		diapo->volume(0.0f);
		screen = diapo;
		screen_item = new ScreenItem(this, diapo, diapo, SIT_DIAPO, manual, false, false);
	}
	else if (archive->type() == "Web") {
		WebScreen *web = new WebScreen(name, entity, QSize(1024, 768));
		for (int i = 0; i < archive->get_item_count(); i++) {
			if (archive->get_item(i)->mime() == "url") {
				QUrl url(archive->get_item(i)->url());
				if (url.scheme().isEmpty())
					web->set_url(QCoreApplication::applicationDirPath() + "/" + archive->get_item(i)->url());
				else
					web->set_url(archive->get_item(i)->url());
				break;
			}
		}		
		screen = web;
		screen_item = new ScreenItem(this, web, web, SIT_WEB, manual, false, true);
	}
	if (!screen) {
		qWarning() << "[ScreenService::create_screen] unsupported archive type " + archive->type();
		return NULL;
	}	
	_screens.insert(name, screen_item);
	_items.append(screen_item);
	//compute aabb box
	screen->entity()->getWorldBoundingBox(true);
	return screen;
}

void ScreenService::destroy_screen(QString name)
{
	ScreenItem *item = _screens.value(name, NULL);
	if (item) {
		const int index = _items.indexOf(item);
		_items.remove(index);
		delete item;
		_screens.remove(name);
	}	
}

Screen *ScreenService::get_screen_by_name(QString name)
{
	ScreenItem *item = _screens.value(name, NULL);
	if (item)
		return item->screen;
	return NULL;
}

Screen *ScreenService::get_screen_by_index(int index)
{
	if (index >= 0 && index < _items.size())
		return _items[index]->screen;
	return NULL;
}

int ScreenService::get_screen_count()
{
	return _items.size();
}

bool ScreenService::load_from_file(QString file_name)
{
	QDomDocument doc("screen_manager");
	QFile file(file_name);
	if (!file.open(QIODevice::ReadOnly | QFile::Text))
		return false;
	QString err_msg;
	int err_line, err_column;
	if (!doc.setContent(&file, false, &err_msg, &err_line, &err_column)) {
		qWarning() << "[ScreenService::load_from_file] XML Parse Error: " + err_msg + " @ line " + qNum(err_line) + ", column" + qNum(err_column);
		file.close();
		return false;
	}
	file.close();
	QDomElement docElem = doc.documentElement();
	if (docElem.tagName() == "screens") {
		QDomNode screen_node = docElem.firstChild();
		while(!screen_node.isNull()) {
			QDomElement screen_element = screen_node.toElement(); // try to convert the node to an element.
			if(!screen_element.isNull() && screen_element.tagName() == "screen") {
				QDomNamedNodeMap att = screen_element.attributes();
				QDomNode name_node = att.namedItem("name");
				QDomNode entity_node = att.namedItem("entity");
				QDomNode ressource_node = att.namedItem("ressource");
				QDomNode manual_node = att.namedItem("manual");
				if (!name_node.isNull() && !entity_node.isNull() && !ressource_node.isNull()) {
					const QString screen_name = name_node.toAttr().value();
					const bool manual = !manual_node.isNull() && manual_node.toAttr().value() == "true";
					if (!create_media_screen(screen_name, entity_node.toAttr().value(), ressource_node.toAttr().value(), manual))
						qDebug() << "[ScreenService::load_from_file] unable to create media screen " + screen_name;
				}
			}
			screen_node = screen_node.nextSibling();
		}
	}
	return true;
}

int ScreenService::_global_time()
{
	return World::instance()->net()->global_midnight_time();
}

int ScreenService::get_new_image_level(QString name)
{
	if (_remaining_weight < 0)
		return -1;
	ScreenItem *item = _screens.value(name, NULL);
	QList<ScreenItem *>::iterator it;
	for (it = _sorted_list.begin(); it != _sorted_list.end(); ++it)
		if (*it == item)
			break;
	if (it == _sorted_list.end())
		return -1;
	_remaining_weight = _cascaded_adaptation(_remaining_weight + (*it)->image_weight, it, it+1, true, 0.0f, true); 
	if (_remaining_weight < 0)
		return -1;
	return (*it)->image_level;
}

int ScreenService::get_new_sound_level(QString name)
{
	return -1;
}

bool ScreenService::_is_there_one_audio_manual_playing()
{
	for (int i = 0; i < _items.size(); i++)
		if (_items[i]->playing && _items[i]->manual && !_items[i]->muted)
			return true;
	return false;
}

void ScreenService::_do_fade(ScreenItem *item, bool in)
{
	if (item->manual) {
		if (in) { //fade in item and fade out all others
			for (int i = 0; i < _items.size(); i++) {
				if (_items[i] != item)
					_items[i]->fade_out();
			}
			item->fade_in();
		}
		else { //fade out item and fade in all non manuals
			for (int i = 0; i < _items.size(); i++) {
				if (_items[i] != item && !_items[i]->manual)
					_items[i]->fade_in();
			}
			item->fade_out();
		}
	}
	else {
		if (in) { //fade in item and fade out all non manuals
			for (int i = 0; i < _items.size(); i++) {
				if (_items[i] != item && !_items[i]->manual)
					_items[i]->fade_out();
			}
			item->fade_in();
		}
		else //fade out me: might not happens
			item->fade_out();
	}
}

int ScreenService::get_max_weight()
{
	return _max_weight;
}

void ScreenService::set_max_weight(int max_weight)
{
	_max_weight = max_weight;
	qDebug() << "[ScreenService::set_max_weight] max weight " + qNum(max_weight);
}

bool ScreenService::get_show_grid()
{
	return _show_grid;
}

void ScreenService::set_show_grid(bool show_grid)
{
	_show_grid = !show_grid;
	if (_started)
		for (int i = 0; i < _items.size(); i++)
			_items[i]->screen->set_property("show_grid", qNum(show_grid));
}