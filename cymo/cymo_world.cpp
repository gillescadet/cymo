//Gilles Cadet (August 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreConfigFile.h"
#include "OgreEntity.h"
#include "OgreMaterialManager.h"
#include "OgreMeshManager.h"
#include "OgrePass.h"
#include "OgreRenderWindow.h"
#include "OgreRoot.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
#include "OgreTechnique.h"
#include "OgreTerrainSceneManager.h"
#include "OgreTimer.h"
//OGRE_END

#include "cymo_world.h"

#include "cymo_actor.h"
#include "cymo_actor_service_interface.h"
#include "cymo_adaptative_image_interface.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_archive.h"
#include "cymo_archive_manager.h"
#include "cymo_chat_service.h"
#include "cymo_common_image_decoder.h"
#include "cymo_diapo_player_manager.h"
#include "cymo_diapo_web_player_factory.h"
#include "cymo_door_service_interface.h"
#include "cymo_environment_service_interface.h"
#include "cymo_event_handler.h"
#include "cymo_file_stream.h"
#include "cymo_ogre_overlay.h"
#include "cymo_group_service.h"
#include "cymo_ground_service_interface.h"
#include "cymo_flight_manager.h"
#include "cymo_image_codec.h"
#include "cymo_licence_manager.h"
#include "cymo_ogre_draw.h"
#include "cymo_ogre_dynamic_texture.h"
#include "cymo_mirror.h"
#include "cymo_mirror_service_interface.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_client_data_stream.h"
#include "cymo_net_client_messenger.h"
#include "cymo_net_client_replica.h"
#include "cymo_net_game_player.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_object.h"
#include "cymo_net_service.h"
#include "cymo_ogre_dynamic_texture.h"
#include "cymo_ogre_entity_data.h"
#include "cymo_ogre_entity_data_manager.h"
#include "cymo_ogre_ray_tracer.h"
#include "cymo_ogre_rendering_engine.h"
#include "cymo_reactor_service.h"
#include "cymo_replica_service.h"
#include "cymo_robot_service_interface.h"
#include "cymo_scene_parser.h"
#include "cymo_screen_service_interface.h"
#include "cymo_service_manager.h"
#include "cymo_service_manager_world_plugin.h"
#include "cymo_system.h"
#include "cymo_version.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_voice_service.h"
#include "cymo_web_page.h"
#include "cymo_world_event.h"
#include "cymo_world_ui.h"
#include "cymo_world_logic.h"
#include "cymo_zone_manager.h"

#include <QApplication>
#include <QCoreApplication>
#include <QHostInfo>
#include <QNetworkInterface>
#include <QPainter>
#include <QtDebug>
#include <QSettings>
#include <QStringList>
#include <QTextOption>
#include <QUuid>
#include <QXmlSimpleReader>
#include <QUrl>

#define CYMO_WORLD_FORCE_SHOW_INFO_DURATION				10
#define CYMO_WORLD_SHOW_NOTHING							0
#define CYMO_WORLD_SHOW_TIME							1
#define CYMO_WORLD_SHOW_FPS								2
#define CYMO_WORLD_SHOW_VERSION							3
#define CYMO_WORLD_MAX_SHOW_INFO_COUNT					4
#define CYMO_WORLD_SHOW_NOT_VALID_LICENCE				666
#define CYMO_WORLD_NOT_VALID_LICENCE_CLOSING_DURATION	30

//#define DEBUG_CYMO_WORLD_EXTRA
#define DEBUG_CYMO_WORLD_EXTRA_HTML0
#define DEBUG_CYMO_WORLD_EXTRA_HTML1

#define DEBUG_CYMO_WORLD_STAND

using namespace CYMO;

//#define DEBUG_CYMO_WORLD_RTT

template<>
World *Singleton<World>::_instance = NULL;

World::World() :
_camera(NULL),
_group_service(NULL),
_main_viewport(NULL),
_scene_manager(NULL),
_reactor_service(NULL),
_replica_service(NULL),
_net_service(NULL),
_voice_service(NULL),
_world_event_manager(NULL),
_ami(NULL),
_spike(0),
_config_mode("unknown"),
_connection_type("unknown"),
_config_state_comment("unknown"),
_config_state_id(-1),
_message_texture(NULL),
_force_show_info(CYMO_WORLD_SHOW_NOT_VALID_LICENCE),
_force_show_info_time(0),
_show_info(CYMO_WORLD_SHOW_NOTHING),
_show_info_repaint_time(0.0f),
_force_closing_time(-1.0f),
_debug_service_update_time(0.0f)
{	
}

World::~World()
{	
	if (!_scene_manager) 
		return;
	for (int i = 0; i < _services.size(); i++) {
		_services[i]->stop();
		ServiceManager::instance()->destroy_service(_services[i]);
	}
	if (_world_event_manager)
		delete _world_event_manager;
	_unload_world();
	Ogre::Root::getSingleton().destroySceneManager(_scene_manager);
	delete _entity_data_manager;
	delete _ray_tracer;	
	delete _ami;
}

bool World::_mesh_has_normal_map(const QString &mesh_name)
{
	Ogre::MeshPtr mesh = static_cast<Ogre::MeshPtr>(Ogre::MeshManager::getSingleton().getByName(mesh_name.toStdString()));
	//HACK: VERY BAD TRICK to find a normal mapped material
	//Check if the texture file name ended with "_nm" like "toto_nm.png"
	Ogre::Mesh::SubMeshIterator smi = mesh->getSubMeshIterator();
	while (smi.hasMoreElements()) { //loop over sub meshes
		Ogre::SubMesh *sub_mesh = smi.getNext();
		const Ogre::String mat_name = sub_mesh->getMaterialName();
		const QString qmat_name = QString::fromStdString(mat_name);
		if (_normal_map_material_checked.contains(qmat_name)) { 
			if (_normal_map_material_checked.value(qmat_name))
				return true; //one material need normal map
			continue; //check other materials
		}		
		Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName(mat_name);
		if (material.isNull())
			material = Ogre::MaterialManager::getSingleton().load(mat_name, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
		Ogre::Material::TechniqueIterator ti = material->getTechniqueIterator();
		while (ti.hasMoreElements()) { //loop over techniques
			Ogre::Technique* technique = ti.getNext();
			Ogre::Technique::PassIterator pi = technique->getPassIterator();
			while (pi.hasMoreElements()) { //loop over passes
				Ogre::Pass *pass = pi.getNext();
				Ogre::Pass::TextureUnitStateIterator tui = pass->getTextureUnitStateIterator();
				while (tui.hasMoreElements()) { //loop over texture units
					Ogre::TextureUnitState *texture_unit = tui.getNext();
					//check texture name
					QStringList tokens = QString::fromStdString(texture_unit->getTextureName()).split('.');
					if (tokens.count() >= 2 && tokens.at(0).right(3) == "_nm") { //texture name (without extension) ended with "_nm"
						_normal_map_material_checked.insert(qmat_name, true);
						return true;
					}
				}
			}
		}
		_normal_map_material_checked.insert(qmat_name, false);
	}
	return false;
}

bool World::initialise()
{		
	_ami = new AsynchronousMethodInvoker<World>(AsynchronousMethodEventQueue::instance(), this);		
	//Create the generic scene manager
#if 0
	_scene_manager = Ogre::Root::getSingleton().createSceneManager(Ogre::ST_GENERIC, "GenericSceneManager");
#else
	_scene_manager = Ogre::Root::getSingleton().createSceneManager("TerrainSceneManager");
#endif
	_initialise_config();
	//_scene_manager->setAmbientLight( Ogre::ColourValue( 1, 1, 1 ) );
	_scene_manager->setAmbientLight(Ogre::ColourValue::Black);	
	//Entity Data Manager
	_entity_data_manager = new OgreEntityDataManager;
	//Ray Tracer
	_ray_tracer = new OgreRayTracer(_scene_manager, _entity_data_manager);
	//Overlays
	_dynamic_overlay = new OgreOverlay("dynamic_overlay");	
	_static_overlay = new OgreOverlay("static_overlay");	
	_message_overlay = new OgreOverlay("message_overlay");
	_debug_object = new Ogre::ManualObject("world_debug_object");
	//Must be called before all services creation
	ServiceManager::instance()->register_plugin(ServiceManagerWorldPlugin::create());
	//Actor service
	_actor_service = ServiceManager::instance()->create_service("ACTOR");
	if (!_actor_service) {
		qWarning() << "[World::initialise] unable to create actor service";
		return false;
	}
	_services.append(_actor_service);
	if (!_actor_service->initialise())
		return false;	
	_actor_service->start();
	//Door service
	_door_service = ServiceManager::instance()->create_service("DOOR");
	if (!_door_service) {
		qWarning() << "[World::initialise] unable to create door service";
		return false;
	}
	_services.append(_door_service);
	if (!_door_service->initialise())
		return false;	
	_door_service->start();
	//Environment service
	_environment_service = ServiceManager::instance()->create_service("ENVIRONMENT");
	if (!_environment_service) {
		qWarning() << "[World::initialise] unable to create environment service";
		return false;
	}
	_services.append(_environment_service);
	if (!_environment_service->initialise())
		return false;	
	_environment_service->start();		
	//Ground service
	_ground_service = ServiceManager::instance()->create_service("GROUND");
	if (!_ground_service) {
		qWarning() << "[World::initialise] unable to create ground service";
		return false;
	}
	_services.append(_ground_service);
	if (!_ground_service->initialise())
		return false;	
	_ground_service->start();
	//Mirror service
	_mirror_service = ServiceManager::instance()->create_service("MIRROR");
	if (!_mirror_service) {
		qWarning() << "[World::initialise] unable to create mirror service";
		return false;
	}
	_services.append(_mirror_service);
	if (!_mirror_service->initialise())
		return false;	
	_mirror_service->start();		
	//Net service	
	_net_service = ServiceManager::instance()->create_service("NET");
	if (!_net_service) {
		qWarning() << "[World::initialise] unable to create net service";
		return false;
	}
	_services.append(_net_service);
	if (!_net_service->initialise())
		return false;	
	_net_service->start();		
	//Robot service
	_robot_service = ServiceManager::instance()->create_service("ROBOT");
	if (!_robot_service) {
		qWarning() << "[World::initialise] unable to create robot service";
		return false;
	}
	_services.append(_robot_service);
	if (!_robot_service->initialise())
		return false;	
	_robot_service->start();	
	//Reactor service
	_reactor_service = ServiceManager::instance()->create_service("REACTOR");
	if (!_reactor_service) {
		qWarning() << "[World::initialise] unable to create reactor service";
		return false;
	}
	_services.append(_reactor_service);
	if (!_reactor_service->initialise())
		return false;	
	_reactor_service->start();
	//Visibility service
	_visibility_service = ServiceManager::instance()->create_service("VISIBILITY");
	if (!_visibility_service) {
		qWarning() << "[World::initialise] unable to create visibility service";
		return false;
	}
	_services.append(_visibility_service);
	if (!_visibility_service->initialise())
		return false;	
	_visibility_service->start();
	//Screen service
	_screen_service = ServiceManager::instance()->create_service("SCREEN");
	if (!_screen_service) {
		qWarning() << "[World::initialise] unable to create screen service";
		return false;
	}
	_services.append(_screen_service);
	if (!_screen_service->initialise())
		return false;	
	_screen_service->start();		
	//Events
	_event_manager = EventManager::instance();
	_event_manager->register_type("change_camera_logic");
	_event_manager->register_type("hide_widget");
	_event_manager->register_type("message");
	_event_manager->register_type("update_screens_size");
	_world_event_manager = new WorldEventManager;
	_world_event_manager->register_event("asynchronous_method", WRT_ASYNCHRONOUS_METHOD);
	_world_event_manager->register_event("change_camera_logic", WRT_CHANGE_CAMERA_LOGIC);
	_world_event_manager->register_event("connected", WRT_CONNECTED);
	_world_event_manager->register_event("delete_player", WRT_DELETE_PLAYER);
	_world_event_manager->register_event("hide_widget", WRT_HIDE_WIDGET);
	_world_event_manager->register_event("message", WRT_MESSAGE);
	_world_event_manager->register_event("new_player", WRT_NEW_PLAYER); 	
	_world_event_manager->register_event("update_screens_size", WRT_UPDATE_SCREENS_SIZE); 	
	_world_event_manager->register_service(_actor_service);
	_world_event_manager->register_service(_net_service);	
	_world_event_manager->register_service(_screen_service);	
	//Misc
	ImageCodec::instance()->register_decoder(new CommonImageDecoder);
	DiapoPlayerManager::instance()->register_media_player_factory(new DiapoWebPlayerFactory);
	return true;
}

void World::_initialise_config()
{
	//load CyMO configuration file
	QSettings settings(QCoreApplication::applicationDirPath() + "/cymo.ini", QSettings::IniFormat);
	_config_mode = settings.value("main/mode").toString();
	_connection_type = settings.value("main/connection_type").toString();
	_config_params.insert("main/archive", QCoreApplication::applicationDirPath() + "/" +  settings.value("main/archive").toString());
	_config_params.insert("main/key", settings.value("main/key").toString());
	_config_params.insert("net/login", settings.value("net/login").toString());
	if (_config_params["net/login"].indexOf("%1") < 0)
		_config_params["net/login"] += " (#%1)";
	_config_params.insert("net/master_ip", settings.value("net/master_ip").toString());
	_config_params.insert("net/master_port", settings.value("net/master_port").toString());
	_config_params.insert("net/max_bandwidth", settings.value("net/max_bandwidth").toString());	
	qDebug() << "[World::_initialise_config] mode " + _config_mode;
	for (KeyValueList::iterator it = _config_params.begin(); it != _config_params.end(); ++it)
		qDebug() << "[World::_initialise_config] param " + it.key() + "= " + it.value();
	_config_state_comment = "initialising";
	_config_state_id = _config_mode == "release" ? 0 : -1;
	// Load resource paths from config file
	Ogre::ConfigFile cf;
	cf.load("resources.ini");
	// Go through all sections & settings in the file
	Ogre::ConfigFile::SectionIterator seci = cf.getSectionIterator();
	Ogre::String secName, typeName, archName;
	while (seci.hasMoreElements()) {
		secName = seci.peekNextKey();
		Ogre::ConfigFile::SettingsMultiMap *settings = seci.getNext();
		Ogre::ConfigFile::SettingsMultiMap::iterator i;
		for (i = settings->begin(); i != settings->end(); ++i) {
			typeName = i->first;
			archName = i->second;
			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(archName, typeName, secName);
		}
	}
	Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
}

void World::_unload_world()
{
	WorldLogic::instance()->detach_logics();
	WorldUI::instance()->detach_widgets();	
	//remove all viewports and cameras
	OgreRenderingEngine::instance()->render_window()->removeAllViewports();
	_scene_manager->destroyAllCameras();
	_camera = NULL;
	_main_viewport = NULL;
	//clear some data
	if (_replica_service)
		replica()->remove_all();
	_event_handlers.clear();
	_entity_data_manager->clear();
	_ray_tracer->clear();
	_dynamic_overlay->clear();
	_static_overlay->clear();
	_message_overlay->clear();
	_debug_object->clear();
	if (_message_texture) {
		delete _message_texture;
		_message_texture = NULL;
	}
	_scene_manager->clearScene();
	_normal_map_material_checked.clear();	
}

void World::_load_world(QString archive_filename)
{
	//clear some data
	_unload_world();

	ArchiveManager &archive_manager = *ArchiveManager::instance();
	archive_manager.add_listener(this);
	archive_manager.load_from_file(archive_filename);

	//load world main files
	const ArchiveManager::ArchiveList *world_archive_list = archive_manager.get_archives_by_type("World");	
	if (world_archive_list) {
		const Archive *world_items = world_archive_list->at(0); //there must have only one World archive
		qWarning() << "[World::_load_world] " + qNum(world_items->get_item_count()) + " world items in " + archive_filename;
		for (int i = 0; i < world_items->get_item_count(); i++) {
			if (world_items->get_item(i)->mime() == "xml/scene") { 
				SceneParser parser(_scene_manager);
				QXmlSimpleReader reader;
				reader.setContentHandler(&parser);
				reader.setErrorHandler(&parser);
				QFile file(QCoreApplication::applicationDirPath() + world_items->get_item(i)->url());
				file.open(QFile::ReadOnly | QFile::Text);
				QXmlInputSource xmlInputSource(&file);
				reader.parse(xmlInputSource);	
				if (!_camera && _scene_manager->getCameraIterator().hasMoreElements()) { //create the first camera 
					//Now create a viewport, using the first camera found in the scene.
					_camera = _scene_manager->getCameraIterator().peekNextValue();
					if (_camera)
						_main_viewport = OgreRenderingEngine::instance()->render_window()->addViewport(_camera);
				}				
			}
			else if (world_items->get_item(i)->mime() == "xml/screens") { 
				QString file_name(QCoreApplication::applicationDirPath() + world_items->get_item(i)->url());
				screen_service()->load_from_file(file_name);
			}
			else if (world_items->get_item(i)->mime() == "xml/zones") { 
				QString file_name(QCoreApplication::applicationDirPath() + world_items->get_item(i)->url());
				ZoneManager::instance()->load_from_file(file_name);
			}
			else if (world_items->get_item(i)->mime() == "xml/flights") { 
				QString file_name(QCoreApplication::applicationDirPath() + world_items->get_item(i)->url());
				FlightManager::instance()->load_from_file(file_name);
			}
		}
	}		
	else
		qWarning() << "[World::_load_world] no World type archive in " + archive_filename;
#ifdef DEBUG_CYMO_WORLD_EXTRA
#ifdef DEBUG_CYMO_WORLD_EXTRA_HTML0
	Ogre::MeshManager::getSingleton().createPlane("html_mesh0", 
		Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, Ogre::Plane(Ogre::Vector3::NEGATIVE_UNIT_Z, 0), 2.0f, 1.5f);				
	Ogre::Entity *html0_entity = World::instance()->_get_scene_manager()->createEntity("html0_entity", "html_mesh0");
	Ogre::SceneNode *html0_node = World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();	
	html0_node->attachObject(html0_entity);
	html0_node->setPosition(200, 93, 250);
	screen_service()->create_media_screen("html0_screen", "html0_entity", "html0", false);
#endif
#ifdef DEBUG_CYMO_WORLD_EXTRA_HTML1
	Ogre::MeshManager::getSingleton().createPlane("html_mesh1", 
		Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, Ogre::Plane(Ogre::Vector3::UNIT_Z, 0), 2.0f, 1.5f);				
	Ogre::Entity *html1_entity = World::instance()->_get_scene_manager()->createEntity("html1_entity", "html_mesh1");
	Ogre::SceneNode *html1_node = World::instance()->_get_scene_manager()->getRootSceneNode()->createChildSceneNode();	
	html1_node->attachObject(html1_entity);
	html1_node->setPosition(200, 93, 250.1);
	screen_service()->create_media_screen("html1_screen", "html1_entity", "html1", false);
#endif
#endif
	//Init overlays
	_scene_manager->getRootSceneNode()->createChildSceneNode()->attachObject(_dynamic_overlay);
	_scene_manager->getRootSceneNode()->createChildSceneNode()->attachObject(_static_overlay);	
	_scene_manager->getRootSceneNode()->createChildSceneNode()->attachObject(_message_overlay);	
	_scene_manager->getRootSceneNode()->createChildSceneNode()->attachObject(_debug_object);	

#ifdef DEBUG_CYMO_WORLD_RTT
	Ogre::AxisAlignedBox box_screen(
		Ogre::Vector3(0.65, 0.65, 0.0f),
		Ogre::Vector3(0.95, 0.95, 0.0f));
	if (_visibility_service->is_started()) {
		_static_overlay->draw_texture(box_screen, "visibility_buffer_texture");
		box_screen.getMinimum() += Ogre::Vector3(0, -0.35, 0);
		box_screen.getMaximum() += Ogre::Vector3(0, -0.35, 0);
	}
	if (_mirror_service->is_started()) {
		for (int i = 0; i < mirror_service()->get_mirror_count(); i++) {
			Mirror *mirror = mirror_service()->get_mirror_by_index(i);
			_static_overlay->draw_texture(box_screen, mirror->texture_name());
			box_screen.getMinimum() += Ogre::Vector3(0, -0.35, 0);
			box_screen.getMaximum() += Ogre::Vector3(0, -0.35, 0);
		}
	}
	if (_static_overlay->getNumSections())
		_static_overlay->setBoundingBox(Ogre::AxisAlignedBox::BOX_INFINITE);
#endif
#if 1
	_message_texture = new OgreDynamicTexture("message_texture", QSize(512, 64));
	Ogre::AxisAlignedBox message_screen(Ogre::Vector3(-1, -0.85, 0), Ogre::Vector3(1, -0.65, 0));
	_message_overlay->draw_texture(message_screen, "message_texture", true);
	if (_message_overlay->getNumSections())
		_message_overlay->setBoundingBox(Ogre::AxisAlignedBox::BOX_INFINITE);
	_message_overlay->setVisible(false);
#endif
	WorldLogic::instance()->attach_logics();
	WorldUI::instance()->attach_widgets();
}

Ogre::Vector2 World::_normalize_screen_pos(float x, float y)
{
	return Ogre::Vector2((x + 1.0f) * 0.5, 1.0f - ((y + 1.0f) * 0.5));
}

void World::_log()
{
	QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();    
	QVector<QString> mac_addresses;
	for (QList<QNetworkInterface>::iterator it = interfaces.begin(); it != interfaces.end(); ++it) {
		QNetworkInterface &ni = *it;
		if (ni.isValid()) {
			QString address = ni.hardwareAddress().simplified();
			if (!address.isEmpty()) {
				if (mac_addresses.indexOf(ni.hardwareAddress()) < 0) {
					int digit_count = 0;
					for (int i = 0; i < address.size(); i++) {
						if (address[i].isLetterOrNumber()) {
							digit_count += 
								(address[i].isDigit() && address[i].digitValue() > 0) ||
								(address[i] >= 'a' && address[i] <= 'f') || 
								(address[i] >= 'A' && address[i] <= 'F');
						}										
					}
					if (digit_count > 2)
						mac_addresses.append(address);
				}
			}
		}
	}	
	const QString local_host = QHostInfo::localHostName();
	LicenceManager *lm = LicenceManager::instance();	
	lm->print();
	if (lm->is_valid() && !lm->is_bad_owner(local_host))
		_force_show_info = lm->get_mode();
	else {
		_force_show_info = CYMO_WORLD_SHOW_NOT_VALID_LICENCE;
		_force_closing_time = CYMO_WORLD_NOT_VALID_LICENCE_CLOSING_DURATION;
	}
	_force_show_info_time = 0;
	_show_info = CYMO_WORLD_SHOW_NOTHING;
	KeyValueList params;		
	params.insert("action", "licence_check");	
	params.insert("valid", lm->is_valid() ? "yes" : "no");
	params.insert("key", lm->get_key());
	params.insert("mode", qNum(lm->get_mode()));
	params.insert("expiration", lm->get_last_day().toString());
	params.insert("owner", lm->get_owner());
	params.insert("well formed", QString(lm->is_well_formed() ? "yes" : "no"));
	params.insert("bad owner", QString(lm->is_bad_owner(local_host) ? "yes" : "no"));
	params.insert("expired", QString(lm->has_expired() ? "yes" : "no"));	
	params.insert("local_host", QHostInfo::localHostName());
	for (int i = 0; i < mac_addresses.size(); i++)
		params.insert("mac_address" + qNum(i), mac_addresses[i]);	
	NetGamePlayer::instance()->peer()->log(params);	
}

void World::_on_connected(const QString &server)
{	
	if (server != "master")
		return;
	{ //share params
		//ChatService	
		KeyValueList params;
		_chat_service = static_cast<ChatService *>(ServiceManager::instance()->create_service("CHAT"));
		if (!_chat_service) {
			qWarning() << "[World::_on_connected] unable to create chat service";
			return;
		}
		_services.append(_chat_service);	
		params.insert("messenger_class", "NetMessenger");
		params.insert("messenger_object", "messenger");
		if (_chat_service->initialise(params))
			_chat_service->start();
		else
			qWarning() << "[World::_on_connected] unable to initialise chat service";
		//VoiceService
		_voice_service = static_cast<VoiceService *>(ServiceManager::instance()->create_service("VOICE"));
		if (!_voice_service) {
			qWarning() << "[World::_on_connected] unable to create voice service";
			return;
		}
		_services.append(_voice_service);
		params.insert("codec", "SPEEX");
		params.insert("rate", qNum(16000));
		params.insert("channel_count", qNum(1));
		params.insert("sample_size", qNum(2));
		if (_voice_service->initialise(params))
			_voice_service->start();
		else
			qWarning() << "[World::_on_connected] unable to initialise voice service";
	}
	//GroupService	
	_group_service = static_cast<GroupService *>(ServiceManager::instance()->create_service("GROUP"));
	if (!_group_service) {
		qWarning() << "[World::_on_connected] unable to create group service";
		return;
	}
	_services.append(_group_service);
	KeyValueList params;
	params.insert("group_class", "NetGroup");
	params.insert("group_object", "group");
	if (_group_service->initialise(params))
		_group_service->start();
	else
		qWarning() << "[World::_on_connected] unable to initialise group service";
	//ReplicaService
	_replica_service = static_cast<ReplicaService *>(ServiceManager::instance()->create_service("REPLICA"));
	if (!_replica_service) {
		qWarning() << "[World::_on_connected] unable to create replica service";
		return;
	}
	_services.append(_replica_service);	
	if (_replica_service->initialise(params))
		_replica_service->start();
	else
		qWarning() << "[World::_on_connected] unable to initialise replica service";	
	//Events
	_world_event_manager->register_event("chat", WRT_CHAT);		
	_world_event_manager->register_event("group_update", WRT_GROUP_UPDATE);
	_world_event_manager->register_event("join_group", WRT_JOIN_GROUP);	
	_world_event_manager->register_event("main_group_add", WRT_MAIN_GROUP_ADD);
	_world_event_manager->register_event("main_group_del", WRT_MAIN_GROUP_DEL);
	_world_event_manager->register_event("main_group_open", WRT_MAIN_GROUP_OPEN);
	_world_event_manager->register_event("main_group_close", WRT_MAIN_GROUP_CLOSE);	
	_world_event_manager->register_event("quit_group", WRT_QUIT_GROUP);
	_world_event_manager->register_event("talk", WRT_TALK);
	_world_event_manager->register_service(_actor_service); //second registration
	_world_event_manager->register_service(_net_service);	//second registration
	_world_event_manager->register_service(_chat_service);
	_world_event_manager->register_service(_group_service);
	_world_event_manager->register_service(_replica_service);
	_world_event_manager->register_service(_voice_service);
	//Log
	_log();
	//debug services
	if (_config_mode == "debug") {
		_debug_services.append(_voice_service);
	}
}

void World::_process_events(float delta_time)
{
	Event *event;
	while (event = _event_manager->dequeue_event()) { //process all net events
		WorldEvent *world_event = _world_event_manager->get_event(event->type());
		if (!world_event) //not registred event
			continue;
		//dispatch to services
		world_event->dispatch_event(event);
		//local processing
		switch(world_event->registred_type()) {
			case WRT_ASYNCHRONOUS_METHOD:
				{
					const AsynchronousMethodBase *method = AsynchronousMethodEventQueue::instance()->dequeue(event);
					method->execute();
				}
				break;
			case WRT_CHAT:
				{
					//WorldUI::instance()->active_widget("messenger", "add_message", event->params());
					const int peer_id = event->params().value("from_peer_id", "-1").toInt();
					if (peer_id >= 0) {
						QString player = net()->player_name(peer_id);
						if (peer_id == net()->player_id())
							_show_message("Vous dîtes : \"" + event->params().value("text") + "\"", WMT_PLAYER);
						else
							_show_message(player + " dit : \"" + event->params().value("text") + "\"", WMT_PLAYER);
					}
				}
				break;
			case WRT_CONNECTED:
				_on_connected(event->params().value("server"));
				break;
			case WRT_DELETE_PLAYER:
				break;
			case WRT_CHANGE_CAMERA_LOGIC:
			case WRT_MAIN_GROUP_ADD:
			case WRT_MAIN_GROUP_DEL:
			case WRT_MAIN_GROUP_OPEN:
			case WRT_MAIN_GROUP_CLOSE:
			case WRT_MESSAGE:
				WorldLogic::instance()->game_event(event);
				break;	
			case WRT_UPDATE_SCREENS_SIZE:
				_update_screens_size(event->params());
				break;
		}		
		_event_manager->destroy_event(event);
	}
}

void World::pre_update(float delta_time)
{
	//update camera
	if (_camera)
		WorldLogic::instance()->update(*_camera, delta_time);
	//draw overlay
	_dynamic_overlay->clear();	
	if (_dynamic_overlay->getNumSections())
		_dynamic_overlay->setBoundingBox(Ogre::AxisAlignedBox::BOX_INFINITE);
	//services
	if (_camera) {
		for (int i = 0; i < _services.size(); i++)
			if (_services[i]->is_started())
				_services[i]->pre_update(delta_time);
	}
}

void World::update(float delta_time)
{
	//initial config
	if (_config_state_id >= 0)
		_process_config();
	//world events
	_process_events(delta_time);
	//services
	for (int i = 0; i < _services.size(); i++)
		if (_services[i]->is_started())
			_services[i]->update(delta_time);
	if (!_camera)
		return;
	//udpate head position
	DoorServiceInterface *ds = door_service();
	if (ds) {
		Actor *main_actor = World::instance()->actor_service()->get_main_actor();
		if (main_actor)
			ds->set_head_position(main_actor->get_head_position(false));
		else
			ds->set_head_position(_camera->getRealPosition());
	}
	//overlays	
	if (_message_overlay) {
		if (_force_show_info_time >= 0) {
			_force_show_info_time += delta_time;
			if (_force_show_info_time > CYMO_WORLD_FORCE_SHOW_INFO_DURATION) {
				_show_info = _force_show_info;
				_force_show_info_time = -1;
			}
		}
		_show_info_repaint_time += delta_time;
		if (_show_info && _show_info_repaint_time >= 0.05f) {
			_show_info_message();
			_show_info_repaint_time = 0.0f;
		}
	}
	if (_force_closing_time != -1.0f) {
		_force_closing_time -= delta_time;
		if (_force_closing_time < 0) {
			_force_closing_time = -1;
			qDebug() << "[World::update] application close forced";
			QApplication::quit();
		}
	}
#ifdef DEBUG_CYMO_WORLD_STAND
	static Ogre::SceneNode *stand_node = NULL;
	if (!stand_node && _scene_manager->hasSceneNode("stand"))
		stand_node = _scene_manager->getSceneNode("stand");
	if (stand_node)
		stand_node->rotate(Ogre::Vector3::UNIT_Y, -0.5f * Ogre::Radian(delta_time));
#endif
	//debug services
	if (_debug_services.size()) {
		_debug_service_update_time += delta_time;
		if (_debug_service_update_time >= 0.25f) {
			_debug_service_update_time = 0.0f;
			for (int i = 0; i < _debug_services.size(); i++) {
				Service *service = _debug_services[i];
				const QString widget_name = service->name() + "_stats";
				if (!_debug_service_widgets.contains(widget_name)) {
					WorldUI::instance()->create_widget(widget_name, KeyValueList("class", "Stats"));
					_debug_service_widgets.insert(widget_name);
				}
				KeyValueList stat_list;
				service->get_statistics(stat_list);
				WorldUI::instance()->active_widget(widget_name, "set", stat_list);
			}
		}
	}
}

void World::post_update(float delta_time)
{		
	Ogre::RenderTarget::FrameStats stats = OgreRenderingEngine::instance()->render_window()->getStatistics();
	_ave_fps.add(stats.lastFPS);
	_ave_batch_count.add(stats.batchCount);
	_ave_triangle_count.add(stats.triangleCount);
	if (delta_time > 0.050) {
		_spike = 300;
		//qDebug() << "[World::post_update] spike " + qNum(delta_time);
	}
	else if (_spike)
		_spike--;
	if (_ave_fps.is_updated()) {
		KeyValueList params;
		params.insert("fps", qNum(_ave_fps.average()));
		params.insert("batch_count", qNum(_ave_batch_count.average()));
		params.insert("triangle_count", qNum(_ave_triangle_count.average()));
		params.insert("spike", qNum(_spike));
		WorldUI::instance()->active_widget("stats", "update", params);
		//ray tracing traces
		_ray_tracer->print_stats();
	}
}

float World::_get_eye_distance(Ogre::Entity *entity)
{
	return (entity->getWorldBoundingSphere().getCenter() - _camera->getPosition()).length();
}

ChatServiceInterface *World::chat()
{
	if (_chat_service && _chat_service->is_started())
		return static_cast<ChatServiceInterface *>(_chat_service->service_interface());
	return NULL;
}

ActorServiceInterface *World::actor_service()
{
	if (_actor_service && _actor_service->is_started())
		return static_cast<ActorServiceInterface *>(_actor_service->service_interface());
	return NULL;
}

DoorServiceInterface *World::door_service()
{
	if (_door_service && _door_service->is_started())
		return static_cast<DoorServiceInterface *>(_door_service->service_interface());
	return NULL;
}

EnvironmentServiceInterface *World::environment()
{
	if (_environment_service && _environment_service->is_started())
		return static_cast<EnvironmentServiceInterface *>(_environment_service->service_interface());
	return NULL;
}

GroundServiceInterface *World::ground_service()
{
	if (_ground_service && _ground_service->is_started())
		return static_cast<GroundServiceInterface *>(_ground_service->service_interface());
	return NULL;
}

MirrorServiceInterface *World::mirror_service()
{
	if (_mirror_service && _mirror_service->is_started())
		return static_cast<MirrorServiceInterface *>(_mirror_service->service_interface());
	return NULL;
}

ReactorServiceInterface *World::reactor_service()
{
	if (_reactor_service && _reactor_service->is_started())
		return static_cast<ReactorServiceInterface *>(_reactor_service->service_interface());
	return NULL;
}

RobotServiceInterface *World::robot_service()
{
	if (_robot_service && _robot_service->is_started())
		return static_cast<RobotServiceInterface *>(_robot_service->service_interface());
	return NULL;
}

ScreenServiceInterface *World::screen_service()
{
	if (_screen_service && _screen_service->is_started())
		return static_cast<ScreenServiceInterface *>(_screen_service->service_interface());
	return NULL;
}

VisibilityServiceInterface *World::visibility_service()
{
	if (_visibility_service && _visibility_service->is_started())
		return static_cast<VisibilityServiceInterface *>(_visibility_service->service_interface());
	return NULL;
}

GroupServiceInterface *World::group_service()
{
	if (_group_service && _group_service->is_started())
		return static_cast<GroupServiceInterface *>(_group_service->service_interface());
	return NULL;
}

NetServiceInterface *World::net()
{
	if (_net_service && _net_service->is_started())
		return static_cast<NetServiceInterface *>(_net_service->service_interface());
	return NULL;
}

ReplicaServiceInterface *World::replica()
{
	if (_replica_service && _replica_service->is_started())
		return static_cast<ReplicaServiceInterface *>(_replica_service->service_interface());
	return NULL;
}

VoiceServiceInterface *World::voice()
{
	if (_voice_service && _voice_service->is_started())
		return static_cast<VoiceServiceInterface *>(_voice_service->service_interface());
	return NULL;
}

QString World::get_connection_type()
{
	return _ami->invoke(&World::_get_connection_type);
}

QString World::get_mode()
{
	return _ami->invoke(&World::_get_mode);
}

QString World::get_state()
{
	return _ami->invoke(&World::_get_state);
}

void World::load_world(QString filename)
{
	_ami->invoke(&World::_load_world, filename);
}

void World::unload_world()
{
	_ami->invoke(&World::_unload_world);
}

void World::show_message(QString message, WorldMessageType message_type)
{
	_ami->invoke(&World::_show_message, message, message_type);
}

void World::show_messages(QStringList message, WorldMessageType message_type)
{
	_ami->invoke(&World::_show_messages, message, message_type);
}

bool World::is_loaded()
{
	return _camera != NULL;
}

OgreHitPoint World::_get_hit_point(QPoint screen_point, Ogre::Entity *entity)
{
	Ogre::Ray ray = _ray_tracer->ray_camera(*_camera, _main_viewport, screen_point);
	return _ray_tracer->intersect_entity_mesh(ray, entity);
}

OgreEntityData *World::_get_entity_data(Ogre::Entity *entity, QVector<Ogre::VertexElementSemantic> *sems)
{
	return _entity_data_manager->get_entity_data(entity, sems);
}

void World::_release_entity_data(OgreEntityData *entity_data)
{
	_entity_data_manager->release_entity_data(entity_data);
}

void World::_hide_overlays()
{
	_message_overlay->setVisible(false);
	_static_overlay->setVisible(false);
	_dynamic_overlay->setVisible(false);
}

void World::_show_overlays()
{
	_message_overlay->setVisible(_show_info > CYMO_WORLD_SHOW_NOTHING);
	_static_overlay->setVisible(true);
	_dynamic_overlay->setVisible(true);
}

EventHandler *World::_add_event_handler(Ogre::Entity *entity, QObject *object, bool focusable) 
{ 
	if (_event_handlers.contains(entity)) {
		qWarning() << "[World::_add_event_handler] entity " + QString::fromStdString(entity->getName()) + " is already added as event handler";
		return NULL;
	}
	EventHandler *event_handler = new EventHandler(entity, object, focusable);
	_event_handlers.insert(entity, event_handler); 
	return event_handler;
}

void World::_remove_event_handler(Ogre::Entity *entity) 
{ 
	EventHandler *event_handler = _event_handlers.value(entity);
	if (event_handler) {
		_event_handlers.remove(entity);
		delete event_handler;
	}
}

EventHandler *World::_get_event_handler(Ogre::Entity *entity) 
{ 
	return _event_handlers.value(entity, NULL);
}

QString World::_get_connection_type()
{
	return _connection_type;
}

QString World::_get_mode()
{
	return _config_mode;
}

QString World::_get_state()
{
	return _config_state_comment;
}

#if 0

void World::_process_config()
{
	switch(_config_state_id) 
	{
	case 0: //start network
		if (_connection_type == "local") {
			_config_state_comment = "Loading scene";
			_config_state_id = 3;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		else if (net()->connect(_config_params.value("net/master_ip"), _config_params.value("net/master_port").toInt(), _config_params.value("net/login"))) {
			_config_state_comment = "Connecting to MASTER";
			_config_state_id = 1;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		else {
			_config_state_comment = "Error while connecting to Master";
			_config_state_id = -1;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		break;
	case 1:
		if (net()->is_connected("master")) {
			_config_state_comment = "Connecting to Streamer";
			_config_state_id = 2;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		break;
	case 2:
		if (net()->is_connected("streamer")) {
			_config_state_comment = "Loading scene";
			_config_state_id = 3;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		break;
	case 3: //load the world
		_load_world(_config_params.value("main/archive"));
		const int max_weight = _config_params.value("net/max_bandwidth", "0").toInt();
		if (max_weight > 0)
			screen_service()->set_max_weight(max_weight);
		_config_state_comment = "Ready";
		_config_state_id = -1;
		qDebug() << "[World::_process_config] " + _config_state_comment;
		break;
	}
}

#else

void World::_process_config()
{
	switch(_config_state_id) 
	{
	case 0: //load the world
		_config_state_comment = "Loading world";
		_load_world(_config_params.value("main/archive"));
		_config_state_comment = "World loaded: " + _config_params.value("main/archive");
		_config_state_id = 1;
		qDebug() << "[World::_process_config] " + _config_state_comment;
		break;
	case 1: //start network
		if (_connection_type == "local") {
			_config_state_comment = "Loading scene";
			_config_state_id = 4;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		else if (net()->connect(_config_params.value("net/master_ip"), _config_params.value("net/master_port").toInt(), _config_params.value("net/login"))) {
			_config_state_comment = "Connecting to MASTER";
			_config_state_id = 2;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		else {
			_config_state_comment = "Error while connecting to Master";
			_config_state_id = -1;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		break;
	case 2:
		if (net()->is_connected("master")) {
			_config_state_comment = "Connecting to Streamer";
			_config_state_id = 3;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		break;
	case 3:
		if (net()->is_connected("streamer")) {
			_config_state_comment = "Loading scene";
			_config_state_id = 4;
			qDebug() << "[World::_process_config] " + _config_state_comment;
		}
		break;
	case 4: //finish
		const int max_weight = _config_params.value("net/max_bandwidth", "0").toInt();
		if (max_weight > 0)
			screen_service()->set_max_weight(max_weight);		
		_config_state_comment = "Ready";
		_config_state_id = -1;
		qDebug() << "[World::_process_config] " + _config_state_comment;
		break;
	}
}

#endif

void World::_flip_show_info()
{
	_show_info = (_show_info + 1) % CYMO_WORLD_MAX_SHOW_INFO_COUNT;
	if (_force_show_info)
		_force_show_info_time = 0;
}

void World::_show_info_message()
{
	if (_message_overlay) {
		QImage image(_message_texture->size(), QImage::Format_ARGB32);
		QPainter painter;
		painter.begin(&image);
		const QRect full_rect(0, 0, image.size().width(), image.size().height());
		//rendering options
		painter.setRenderHint(QPainter::Antialiasing, true);
		painter.setRenderHint(QPainter::TextAntialiasing, true);
		painter.setCompositionMode(QPainter::CompositionMode_Source);
		//transparent background
		painter.fillRect(full_rect, QColor(0, 0, 0, 0));
		QFont f;		
		f.setPixelSize(24);
		painter.setFont(f);
		QTextOption text_option;
		text_option.setAlignment(Qt::AlignBottom | Qt::AlignHCenter);
		QString str;
		if (_show_info == CYMO_WORLD_SHOW_TIME) {
			int ms = net()->global_midnight_time();
			const int h = ms / (60 * 60 * 1000);
			ms -= h * 60 * 60 * 1000;
			const int m = ms / (60 * 1000);
			ms -= m * 60 * 1000;
			const int s = ms / 1000;
			ms -= s * 1000;
			str = QTime(h, m, s, ms).toString();	
		}
		else if (_show_info == CYMO_WORLD_SHOW_FPS)
			str = qNum(_ave_fps.average()) + " fps";	
		else if (_show_info == CYMO_WORLD_SHOW_VERSION) {
			str = CYMO_TITLE;
			_force_show_info = 0;
		}
		else if (_show_info == CYMO_WORLD_SHOW_NOT_VALID_LICENCE) {
			QPen p = painter.pen();
			p.setColor(Qt::red);
			painter.setPen(p);
			str = "LICENCE NON VALIDE (" + qNum((int)__max(0, _force_closing_time)) + "s)";
			str += "\n";
			str += CYMO_TITLE;
		}
		painter.drawText(full_rect, str, text_option);
		painter.end();
		_message_texture->update(image.bits());
		_message_overlay->setVisible(true);
	}
}

void World::_show_message(QString message, WorldMessageType message_type)
{
	EventType event_message = EventManager::instance()->get_type("message");
	KeyValueList params;
	params.insert("text", message);
	params.insert("type", qNum(message_type));
	_event_manager->enqueue_event(_event_manager->create_event(event_message, params));
}


void World::_show_messages(QStringList messages, WorldMessageType message_type)
{
	for (int i = 0; i < messages.size(); i++)
		_show_message(messages[i], message_type);
}

void World::_on_window_change(QPoint pos, QSize size)
{
	_window_pos = pos;
	_window_size = size;
	if (_message_overlay && !_screen_sizes.isEmpty()) {
		_message_overlay->clear();		
		float new_pos = -0.85f;
		//find the nearest rect
		int nearest_d = INT_MAX;
		QRect nearest_rect;
		QPoint center(pos.x() + size.width() * 0.5, pos.y() + size.height() * 0.5);
		for (int i = 0; i < _screen_sizes.size(); i++) {
			QPoint v = _screen_sizes[i].center() - center;
			const int d = v.x() * v.x() + v.y() * v.y();
			if (d < nearest_d) {
				nearest_d = d;
				nearest_rect = _screen_sizes[i];
			}
		}
		const int y = nearest_rect.height() - (pos.y() + size.height());		
		if (y < 0)
			new_pos += 2.0f * -y / size.height();
		Ogre::AxisAlignedBox message_screen(Ogre::Vector3(-1, new_pos, 0), Ogre::Vector3(1, new_pos + 0.2f, 0));
		_message_overlay->draw_texture(message_screen, "message_texture", true);
		if (_message_overlay->getNumSections())
			_message_overlay->setBoundingBox(Ogre::AxisAlignedBox::BOX_INFINITE);
	}
}

void World::_update_screens_size(KeyValueList params)
{
	_screen_sizes.clear();
	for (KeyValueList::const_iterator it = params.begin(); it != params.end(); ++it) {
		qDebug() << "[World::_update_screens_size] " + it.key() + ": " + it.value();
		QStringList screen_dims = it.value().split(' ');
		if (screen_dims.size() == 4)
			_screen_sizes.append(QRect(screen_dims[0].toInt(), screen_dims[1].toInt(), screen_dims[2].toInt(), screen_dims[3].toInt()));
	}
	if (!_window_size.isEmpty())
		_on_window_change(_window_pos, _window_size);
}

bool World::update_item(ArchiveItem *item, QString &new_url)
{
	if (_connection_type == "force_remote") {
		QUrl url(item->url());		
		const ArchiveMime *mime = ArchiveManager::instance()->get_mime(item->mime());
		if (url.scheme() != NetHandle::SCHEME && mime && mime->class_name == "NetDataStream") { //transform to remote
			url.setScheme(NetHandle::SCHEME);
			url.setHost("streamer");
			if (url.path().indexOf("./") == 0)
				url.setPath(url.path().right(url.path().size()-2));
			url.removeAllQueryItems("class");
			url.addQueryItem("class", mime->class_name);
			new_url = url.toString();
			qDebug() << "[World::update_item] force remote file: " + new_url;
			return true;
		}			
	}
	return false;
}