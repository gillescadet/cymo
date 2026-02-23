//Gilles Cadet (August 2009)

#ifndef CYMO_WORLD_H
#define CYMO_WORLD_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreColourValue.h"
#include "OgreHardwareVertexBuffer.h"
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_archive_manager.h"
#include "cymo_asynchronous_method.h"
#include "cymo_average_number.h"
#include "cymo_event_manager.h"
#include "cymo_game_model.h"
#include "cymo_singleton.h"
#include "cymo_world_interface.h"

#include <QHash>
#include <QObject>
#include <QPoint>
#include <QSizeF>
#include <QStringList>
#include <QRect>
#include <QVector>

namespace Ogre
{
	class Entity;
	class SceneManager;	
}

namespace CYMO
{
	
	class ActorServiceInterface;
	class ChatServiceInterface;
	class DoorServiceInterface;
	class EnvironmentServiceInterface;
	class EventHandler;	
	class GroundServiceInterface;
	class GroupServiceInterface;
	class OgreDynamicTexture;
	class OgreEntityData;
	class OgreEntityDataManager;
	class OgreHitPoint;
	class OgreOverlay;
	class OgreRayTracer;	
	class MessengerComponent;
	class MirrorServiceInterface;
	class NetServiceInterface;
	class ReactorServiceInterface;
	class ReplicaServiceInterface;
	class RobotServiceInterface;
	class ScreenServiceInterface;	
	class Service;
	class VisibilityServiceInterface;
	class VoiceServiceInterface;
	class WorldEventManager;
	
	//World
	class World : public Singleton<World>, public GameModel, public WorldInterface, public ArchiveListener
	{
	public: //thread-safe methods
		QString get_connection_type();
		QString get_mode();
		QString get_state();
		bool is_loaded(); 
		void load_world(QString filename);		
		void show_message(QString message, WorldMessageType message_type);
		void show_messages(QStringList messages, WorldMessageType message_type);
		void unload_world();		

	public: //thread-safe services		
		ActorServiceInterface *actor_service();
		ChatServiceInterface *chat();
		DoorServiceInterface *door_service();
		EnvironmentServiceInterface *environment();
		GroundServiceInterface *ground_service();
		GroupServiceInterface *group_service();
		MirrorServiceInterface *mirror_service();
		NetServiceInterface *net();
		ReactorServiceInterface *reactor_service();
		ReplicaServiceInterface *replica();
		RobotServiceInterface *robot_service();
		ScreenServiceInterface *screen_service();
		VisibilityServiceInterface *visibility_service();
		VoiceServiceInterface *voice();
	
	protected: //overriden from ArchiveListener
		bool update_item(ArchiveItem *item, QString &new_url);

	protected: //ui methods
		EventHandler *_add_event_handler(Ogre::Entity *entity, QObject *object, bool focusable);
		EventHandler *_get_event_handler(Ogre::Entity *entity);
		void _remove_event_handler(Ogre::Entity *entity);

	protected: //geometric methods
		OgreEntityData *_get_entity_data(Ogre::Entity *entity, QVector<Ogre::VertexElementSemantic> *sems);
		float _get_eye_distance(Ogre::Entity *entity);
		OgreHitPoint _get_hit_point(QPoint screen_point, Ogre::Entity *entity);
		void _hide_overlays();
		QString _get_connection_type();
		QString _get_mode();
		QString _get_state();
		void _load_world(QString filename);
		void _unload_world();
		Ogre::Camera *_get_camera() { return _camera; }
		Ogre::Viewport *_get_main_viewport() { return _main_viewport; }
		Ogre::SceneManager *_get_scene_manager() { return _scene_manager; }
		void _release_entity_data(OgreEntityData *entity_data);
		void _show_overlays();		
		void _show_message(QString message, WorldMessageType message_type);
		void _show_messages(QStringList message, WorldMessageType message_type);
		void _flip_show_info();
		void _show_info_message();

	protected: //overriden from GameModel
		bool initialise();				
		void pre_update(float elapsed_time);
		void update(float elapsed_time);
		void post_update(float elapsed_time);

	private:
		World();
		virtual ~World();			

	private: //event methods		
		void _on_connected(const QString &server);
		void _on_new_player(const QString &player_name);		
		void _process_events(float delta_time);

	private: //geometric methods
		bool _mesh_has_normal_map(const QString &mesh_name);		
		Ogre::Vector2 _normalize_screen_pos(float x, float y);

	private: //internal methods
		void _add_service(Service *service);
		void _initialise_config();
		void _log();
		void _process_config();
		void _on_window_change(QPoint pos, QSize size);
		void _update_screens_size(KeyValueList params);
		
	private: //services
		EventManager *_event_manager;
		WorldEventManager *_world_event_manager;
		QVector<Service *> _services;
		QVector<Service *> _debug_services;
		QSet<QString> _debug_service_widgets;
		Service *_actor_service;
		Service *_chat_service;
		Service *_door_service;
		Service *_environment_service;
		Service *_ground_service;
		Service *_group_service;
		Service *_mirror_service;
		Service *_net_service;
		Service *_reactor_service;
		Service *_replica_service;
		Service *_robot_service;
		Service *_screen_service;
		Service *_visibility_service;
		Service *_voice_service;
		float _debug_service_update_time;

	private: //config
		QString _config_mode;
		QString _connection_type;
		KeyValueList _config_params;
		QString _config_state_comment;
		int _config_state_id;

	private: //ui
		QHash<Ogre::Entity *, EventHandler *> _event_handlers;
		OgreOverlay *_dynamic_overlay;
		OgreOverlay *_static_overlay;
		OgreOverlay *_message_overlay;
		Ogre::ManualObject *_debug_object;
		OgreDynamicTexture *_message_texture;

	private: //geometric
		Ogre::SceneManager* _scene_manager;
		Ogre::Camera *_camera;
		Ogre::Viewport *_main_viewport;
		OgreEntityDataManager *_entity_data_manager;
		OgreRayTracer *_ray_tracer;
		AsynchronousMethodInvoker<World> *_ami;
		AverageNumber<int, int, 10> _ave_fps;
		AverageNumber<int, int, 10> _ave_batch_count;
		AverageNumber<int, int, 10> _ave_triangle_count;
		int _spike;
		QHash<QString, bool> _normal_map_material_checked;
		int _show_info;
		int _force_show_info;
		float _force_show_info_time;
		float _show_info_repaint_time;
		float _force_closing_time;
		QVector<QRect> _screen_sizes;
		QPoint _window_pos;
		QSize _window_size;

		//all my friends...
		friend class Actor;
		friend class ActorItem;
		friend class ActorMoveMotion;
		friend class ActorPointOutMotion;
		friend class ActorService;
		friend class ActorSitMotion;
		friend class ActorWalkMotion;
		friend class CameraLogicWalk;
		friend class CameraLogicFollow;
		friend class EnvironmentService;
		friend class EnvironmentServiceData;
		friend class GroupItem;
		friend class Icon;		
		friend class MeshIcon;
		friend class ActorLookMotion;
		friend class MessageComponent;
		friend class MessengerComponent;
		friend class Mirror;
		friend class MirrorService;
		friend class NavigationEntity;
		friend class NodeTemplateManager;
		friend class Reactor;
		friend class SceneParser;
		friend class Screen;
		friend class ScreenItem;
		friend class ScreenService;		
		friend class Singleton<World>;	
		friend class TeleportationReactor;
		friend class VisibilityService;
		friend class Water;
		friend class WebControllerScreen;
		friend class WebScreen;
		friend class WidgetScreen;
		friend class WorldLogic;		
	};

}

#endif //CYMO_WORLD_H
