//Gilles Cadet (August 2009)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreEntity.h>
#include <OgreMaterialManager.h>
#include <OgreMeshManager.h>
#include <OgreQuaternion.h>
#include <OgreSceneManager.h>
#include <OgreSubMesh.h>
//OGRE_END

#include "cymo_scene_parser.h"

#include "cymo_door_service_interface.h"
#include "cymo_environment_service_interface.h"
#include "cymo_ground_service_interface.h"
#include "cymo_node_template_manager.h"
#include "cymo_mirror.h"
#include "cymo_mirror_service_interface.h"
#include "cymo_reactor_service_interface.h"
#include "cymo_robot.h"
#include "cymo_robot_service_interface.h"
#include "cymo_visibility_service_interface.h"
#include "cymo_world.h"
#include "cymo_zone_manager.h"

#include <QtDebug>

using namespace CYMO;

SceneParser::SceneParser(Ogre::SceneManager* sceneManager) : 
_ignore_node_attributes(false)
{
	_scene_manager = sceneManager;
	_handles.insert("camera", &SceneParser::handle_camera);
	_handles.insert("checkpoint", &SceneParser::handle_checkpoint);
	_handles.insert("clipping", &SceneParser::handle_clipping);
	_handles.insert("colourAmbient", &SceneParser::handle_colour_ambient);
	_handles.insert("colourBackground", &SceneParser::handle_colour_background);
	_handles.insert("colourDiffuse", &SceneParser::handle_colour_diffuse);
	_handles.insert("colourSpecular", &SceneParser::handle_colour_specular);
	_handles.insert("entity", &SceneParser::handle_entity);
	_handles.insert("environment", &SceneParser::handle_environment);	
	_handles.insert("light", &SceneParser::handle_light);
	_handles.insert("lookTarget", &SceneParser::handle_look_target);
	_handles.insert("mirror", &SceneParser::handle_mirror);
	_handles.insert("node", &SceneParser::handle_node);
	_handles.insert("nodes", &SceneParser::handle_nodes);
	_handles.insert("normal", &SceneParser::handle_normal);
	_handles.insert("path", &SceneParser::handle_path);
	_handles.insert("position", &SceneParser::handle_position);
	_handles.insert("quaternion", &SceneParser::handle_quaternion);
	_handles.insert("scale", &SceneParser::handle_scale);
	_handles.insert("scene", &SceneParser::handle_scene);
	_handles.insert("sky", &SceneParser::handle_sky);
	_handles.insert("template", &SceneParser::handle_node_template);
	_handles.insert("terrain", &SceneParser::handle_terrain);
	_handles.insert("skyBox", &SceneParser::handle_sky_box);	
	_handles.insert("vertex", &SceneParser::handle_vertex);	
	_handles.insert("water", &SceneParser::handle_water);
}

bool SceneParser::startElement(const QString & /* namespaceURI */,
								   const QString & /* localName */,
								   const QString &qName,
								   const QXmlAttributes &attributes)
{
	//This will hold a pointer to any ogre object
	//created when processing this XML node.
	void *object = 0;
	//Call the appropriate helper function depending on the XML node type.
	QHash<QString, HANDLE>::iterator it = _handles.find(qName);
	if (it != _handles.end())
		object = (this->*it.value())(attributes);
	else
		qWarning() << "[SceneParser::startElement] unkown element " + qName;
	//Add any created object (or just a null pointer) onto the stack.
	//Later transformations will be applied to this top object.
	int flag = 0;
	if (_parent_items.size())
		flag = _parent_items.top().flag;
	SceneParserItem item(qName, object, flag);
	_parent_items.push(item);
	return true;
}

bool SceneParser::endElement(const QString & /* namespaceURI */,
								 const QString & /* localName */,
								 const QString &qName)
{
	//Pop the top most object off the stack.
	_parent_items.pop();
	return true;
}

void *SceneParser::handle_camera(const QXmlAttributes &attributes)
{	
	SceneParserItem &top_item = _parent_items.top();
	//Camera can be attached to the root node ('nodes'), or one of it's children ('node').
	if ((top_item.element_name == "node") || (top_item.element_name == "nodes")) {
		Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);
		Ogre::Camera* camera = _scene_manager->createCamera(attributes.value("name").toStdString());
		camera->setFOVy(Ogre::Radian(Ogre::Degree(attributes.value("fov").toFloat())));
#if 0 //by convention: CyMO is oriented towards Y up axis (like Ogre...)
		QString up_axis = convert_with_default(attributes.value("up"), "Y");
		if (up_axis == "X") camera->setFixedYawAxis(true, Ogre::Vector3::UNIT_X);
		else if (up_axis == "Y") camera->setFixedYawAxis(true, Ogre::Vector3::UNIT_Y);
		else if (up_axis == "Z") camera->setFixedYawAxis(true, Ogre::Vector3::UNIT_Z);
#endif
		node->attachObject(camera);
		return camera;
	}
	return 0;
}

void *SceneParser::handle_checkpoint(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Checkpoint can be attached to the root node ('nodes'), or one of it's children ('node').
	if ((top_item.element_name == "node") || (top_item.element_name == "nodes")) {		
		Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);		
		const Ogre::Vector3 checkpoint_position = node->_getDerivedPosition();
		const QString checkpoint_name = attributes.value("name");
		const QString checkpoint_scene = convert_with_default(attributes.value("scene"), "main");
		const QString checkpoint_zone = convert_with_default(attributes.value("zone"), "zone_undefined");
		const float checkpoint_radius = convert_with_default(attributes.value("radius"), 1.0f);		
		Checkpoint *checkpoint = World::instance()->ground_service()->create_checkpoint(checkpoint_name, checkpoint_scene, checkpoint_zone, checkpoint_position, checkpoint_radius);
		return checkpoint;
	}
	return 0;
}

void *SceneParser::handle_clipping(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Clipping can be attached to a camera
	if(top_item.element_name == "camera") {
		Ogre::Camera* camera = static_cast<Ogre::Camera*>(top_item.object);
		camera->setNearClipDistance(convert_with_default(attributes.value("nearPlaneDist"), 0.1f));
		camera->setFarClipDistance(convert_with_default(attributes.value("farPlaneDist"), 100.0f));
	}
	return 0;
}

void *SceneParser::handle_colour_ambient(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//colourAmbient can be attached to the environment
	if(top_item.element_name == "environment") {
		float red = convert_with_default(attributes.value("r"), 1.0f);
		float green = convert_with_default(attributes.value("g"), 1.0f);
		float blue = convert_with_default(attributes.value("b"), 1.0f);
		World::instance()->environment()->set_ambient_light(Ogre::ColourValue(red, green, blue));
	}
	return 0;
}

void *SceneParser::handle_colour_background(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//colourAmbient can be attached to the environment
	if(top_item.element_name == "environment") {
		float red = convert_with_default(attributes.value("r"), 1.0f);
		float green = convert_with_default(attributes.value("g"), 1.0f);
		float blue = convert_with_default(attributes.value("b"), 1.0f);
		World::instance()->environment()->set_ambient_light(Ogre::ColourValue(red, green, blue));
	}
	return 0;
}

void *SceneParser::handle_colour_diffuse(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//colourAmbient can be attached to the environment
	if(top_item.element_name == "light") {
		float red = convert_with_default(attributes.value("r"), 1.0f);
		float green = convert_with_default(attributes.value("g"), 1.0f);
		float blue = convert_with_default(attributes.value("b"), 1.0f);
		Ogre::Light* light = static_cast<Ogre::Light*>(top_item.object);
		light->setDiffuseColour(red, green, blue);
	}
	return 0;
}

void *SceneParser::handle_colour_specular(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//colourAmbient can be attached to the environment
	if(top_item.element_name == "light") {
		float red = convert_with_default(attributes.value("r"), 1.0f);
		float green = convert_with_default(attributes.value("g"), 1.0f);
		float blue = convert_with_default(attributes.value("b"), 1.0f);
		Ogre::Light* light = static_cast<Ogre::Light*>(top_item.object);
		light->setSpecularColour(red, green, blue);
	}
	return 0;
}

void *SceneParser::handle_environment(const QXmlAttributes &attributes)
{
	return 0;
}

void *SceneParser::handle_sky(const QXmlAttributes &attributes)
{
	KeyValueList params;
	for (int i = 0; i < attributes.length(); i++)
		params.insert(attributes.qName(i), attributes.value(i));
	World::instance()->environment()->create_sky(params);
	return 0;
}

void *SceneParser::handle_terrain(const QXmlAttributes &attributes)
{
	KeyValueList params;
	for (int i = 0; i < attributes.length(); i++)
		params.insert(attributes.qName(i), attributes.value(i));
	World::instance()->environment()->create_terrain(params);
	return 0;
}

void *SceneParser::handle_water(const QXmlAttributes &attributes)
{
	KeyValueList params;
	for (int i = 0; i < attributes.length(); i++)
		params.insert(attributes.qName(i), attributes.value(i));
	World::instance()->environment()->create_water(params);
	return 0;
}

void *SceneParser::handle_entity(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Entity can be attached to the root node ('nodes'), or one of it's children ('node').
	if((top_item.element_name == "node") || (top_item.element_name == "nodes")) {
		Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);
		QString mesh_name(attributes.value("meshFile"));
		Ogre::Entity* entity = NULL;
		if (mesh_name.isEmpty()) {
			QString mesh_type(attributes.value("mesh_type"));			
			if (mesh_type == "cone")
				entity = _scene_manager->createEntity(attributes.value("name").toStdString(), "prefab_cone.mesh");
			else if (mesh_type == "cube")
				entity = _scene_manager->createEntity(attributes.value("name").toStdString(), "prefab_cube.mesh");
			else if (mesh_type == "cylinder")
				entity = _scene_manager->createEntity(attributes.value("name").toStdString(), "prefab_cylinder.mesh");
			else if (mesh_type == "sphere")
				entity = _scene_manager->createEntity(attributes.value("name").toStdString(), "prefab_sphere.mesh");
			else if (mesh_type == "torus")
				entity = _scene_manager->createEntity(attributes.value("name").toStdString(), "prefab_torus.mesh");
			Q_ASSERT_X(entity, "SceneParser::handle_entity", "null entity");
			qDebug() << "[SceneParser::handle_entity] Built in mesh of type " + mesh_type;
			const float mesh_scale = convert_with_default(attributes.value("mesh_scale"), 1.0f);
			if (mesh_scale > 0.00001f && mesh_scale != 1.0f) {
				Ogre::SceneNode *sub_node = node->createChildSceneNode();
				sub_node->scale(Ogre::Vector3(mesh_scale));
				node = sub_node;
			}
		}
		else {
#if 1
			Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load(mesh_name.toStdString(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);		
			Ogre::Mesh::SubMeshIterator smi = mesh->getSubMeshIterator();
			QString materials;
			while (smi.hasMoreElements()) {
				Ogre::SubMesh *sub_mesh = smi.getNext();
				if (!materials.isEmpty())
					materials += ", ";
				materials += QString::fromStdString(sub_mesh->getMaterialName());
				//check if material is loaded
				Ogre::ResourcePtr ressource = Ogre::MaterialManager::getSingleton().getByName(sub_mesh->getMaterialName());
				if (ressource.isNull())
					materials += " [ERROR NOT LOADED]";
			}
			qDebug() << "[SceneParser::handle_entity] Mesh " + mesh_name + " has materials " + materials;
			if (World::instance()->_mesh_has_normal_map(mesh_name)) {
				qDebug() << "[SceneParser::handle_entity] Mesh " + mesh_name + " has normal map";
				unsigned short src, dest;
				if (!mesh->suggestTangentVectorBuildParams(Ogre::VES_TANGENT, src, dest)) {
					qDebug() << "[SceneParser::handle_entity] Build tangent vectors for mesh " + mesh_name;
					mesh->buildTangentVectors(Ogre::VES_TANGENT, src, dest);
				}
			}		
#endif
			entity = _scene_manager->createEntity(attributes.value("name").toStdString(), mesh_name.toStdString());
		}
		entity->setVisible(convert_with_default(attributes.value("visible"), true));
		node->attachObject(entity);
		if (top_item.flag & SceneParserItem::F_MIRROR)
			_current_mirror->add_mirror_entity(entity);
		Robot *robot = NULL;
		if (top_item.flag & SceneParserItem::F_PATH) { //create a robot to follow the path
			robot = World::instance()->robot_service()->create_robot(entity);
			for (int i = 0; i < _current_path.size(); i++) 
				robot->add_path_point(_current_path[i]);
			robot->set_walk_speed(0.4);
#if 1
			if (mesh_name == "fish.mesh")
				robot->add_animation("swim", true);
#endif
		}
#if 1	//create doors
		if (mesh_name == "space1_door.mesh")
			World::instance()->door_service()->create_door(entity, "open_close_door", 3, 2);
		if (mesh_name == "porte_vitree.mesh")
			World::instance()->door_service()->create_door(entity, "open_close_pv", 3, 2);
#endif
		if (convert_with_default(attributes.value("undetectable"), false) || convert_with_default(attributes.value("invisible"), false)) //check invisibility
			World::instance()->visibility_service()->hide_object(entity);
		if (convert_with_default(attributes.value("ground"), false)) { //check ground
			QString scene = convert_with_default(attributes.value("scene"), "main");
			World::instance()->ground_service()->create_ground_entity(QString::fromStdString(entity->getName()), scene, entity);
		}
		QString navigation_name = attributes.value("navigation");
		if (!navigation_name.isEmpty()) { //check navigation
			QString scene = convert_with_default(attributes.value("scene"), "main");
			World::instance()->ground_service()->create_navigation_entity(navigation_name, scene, entity);
		}
		QString reactor_type = attributes.value("reactor");
		if (!reactor_type.isEmpty()) //check reactor
			World::instance()->reactor_service()->create_reactor(entity, reactor_type);
		QString zone_name = attributes.value("zone");
		if (!zone_name.isEmpty()) //check zone
			ZoneManager::instance()->add_entity(zone_name, entity);
		return entity;
	}
	return 0;
}

void *SceneParser::handle_mirror(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Mirror can be attached to the root node ('nodes'), or one of it's children ('node').
	if((top_item.element_name == "node") || (top_item.element_name == "nodes")) {		
		const QString mirror_name = attributes.value("name");
		_current_mirror = World::instance()->mirror_service()->get_mirror_by_name(mirror_name);
		if (!_current_mirror) {
			_current_mirror = World::instance()->mirror_service()->create_mirror(attributes.value("name"), 
				QSize(convert_with_default(attributes.value("width"), 512), convert_with_default(attributes.value("height"), 512)));
			Ogre::Vector3 plane_normal(attributes.value("pA").toFloat(), attributes.value("pB").toFloat(), attributes.value("pC").toFloat());
			float plane_d = attributes.value("pD").toFloat();
			Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);		
			Ogre::Vector3 pW = node->convertLocalToWorldPosition(-plane_normal * plane_d);
#if 0 
			Ogre::Quaternion qN = Ogre::Vector3::UNIT_Y.getRotationTo(plane_normal);
			Ogre::Quaternion qW = node->convertLocalToWorldOrientation(qN);
			Ogre::Vector3 nW = qW * Ogre::Vector3::UNIT_Y;
			_current_mirror->set_plane(Ogre::Plane(nW, pW));
#else		//no rotation
			_current_mirror->set_plane(Ogre::Plane(plane_normal, pW));
#endif						
		}
		top_item.flag |= SceneParserItem::F_MIRROR;
		return _current_mirror;
	}
	return 0;
}

void *SceneParser::handle_path(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Path can be attached to the root node ('nodes'), or one of it's children ('node').
	if((top_item.element_name == "node") || (top_item.element_name == "nodes")) {		
		_current_path.clear();
		top_item.flag |= SceneParserItem::F_PATH;
		return &_current_path;
	}
	return 0;
}

void *SceneParser::handle_vertex(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Vertex can be attached to the path node
	if((top_item.element_name == "path")) {
		Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(_parent_items.at(_parent_items.size() - 2).object);
		const Ogre::Vector3 node_pos = Ogre::Vector3(attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat());		
		_current_path.append(node_pos);
		return 0;
	}
	return 0;
}

void *SceneParser::handle_node_template(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Node template must be attached to one node
	if (top_item.element_name == "node") {		
		Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);
		const QString template_name = attributes.value("name");
		if (NodeTemplateManager::instance()->create_template(template_name, node)) {
			top_item.flag |= SceneParserItem::F_NODE_TEMPLATE;
			return 0;
		}
		qWarning() << "[SceneParser::handle_node_template] unable to create node template " + template_name;
	}
	return 0;
}

void *SceneParser::handle_light(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Light can be attached to the root node ('nodes'), or one of it's children ('node').
	if((top_item.element_name == "node") || (top_item.element_name == "nodes")) {
		Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);
		Ogre::Light* light = _scene_manager->createLight(attributes.value("name").toStdString());
		QString type = convert_with_default(attributes.value("type"), "point");
		if (type == "point")
		{
			light->setType(Ogre::Light::LT_POINT);
		}
		else if (type == "directional")
		{
			light->setType(Ogre::Light::LT_DIRECTIONAL);
		}
		else if (type == "spot")
		{
			light->setType(Ogre::Light::LT_SPOTLIGHT);
		}
		node->attachObject(light);
		return light;
	}
	return 0;
}

void *SceneParser::handle_look_target(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Entity can be attached to the root node ('nodes'), or one of it's children ('node').
	if(top_item.element_name == "camera") {
		//Nothing to actually do here - lookAt() is called later when we find the position node.
	}
	return 0;
}

void *SceneParser::handle_node(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	//Node can be attached to the root node ('nodes'), or one of it's children ('node').
	if((top_item.element_name == "node") || (top_item.element_name == "nodes")) {
		Ogre::String node_name = attributes.value("name").toStdString();
		Ogre::SceneNode *node;
#if 1
		if (_scene_manager->hasSceneNode(node_name)) { //use already made node to enable multiple file parsing
			node = _scene_manager->getSceneNode(node_name);
			_ignore_node_attributes = true;
			return node;
		}
#endif
		_ignore_node_attributes = false;
		node = static_cast<Ogre::SceneNode*>(top_item.object);
		return node->createChildSceneNode(attributes.value("name").toStdString());
	}
	return 0;
}

void *SceneParser::handle_nodes(const QXmlAttributes &attributes)
{
	//We only expect a single 'nodes' element in the XML, and this should correspond to the root.
	return _scene_manager->getRootSceneNode();
}

void *SceneParser::handle_normal(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();

	Ogre::Vector3 normal(attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat());
	normal.normalise(); //It's not clear whether this should be done, but it seems sensible.

	if (top_item.element_name == "light") {
		Ogre::Light* light = static_cast<Ogre::Light*>(top_item.object);
		light->setDirection(normal);
	}
	else if (top_item.element_name == "camera") {
		Ogre::Camera* camera = static_cast<Ogre::Camera*>(top_item.object);
		camera->setDirection(normal);
	}
	//We haven't created any Ogre objects, so nothing to return
	return 0;
}

void *SceneParser::handle_position(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	if(top_item.element_name == "camera") {
		Ogre::Camera* camera = static_cast<Ogre::Camera*>(top_item.object);
		camera->setPosition(attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat());
	}
	else if(top_item.element_name == "light") {
		Ogre::Light* light = static_cast<Ogre::Light*>(top_item.object);
		light->setPosition(attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat());
	}
	else if(top_item.element_name == "lookTarget") {
		//If we have a lookTarget node, we want to go up another level to find what the lookTarget is attached to.
		SceneParserItem next_item = _parent_items.at(_parent_items.size() - 2);
		//Check if we are setting the lookTarget of a camera...
		if(next_item.element_name == "camera")
		{
			Ogre::Camera* camera = static_cast<Ogre::Camera*>(next_item.object);
			camera->lookAt(attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat());
		}
	}
	else if (top_item.element_name == "node") {
		if (!_ignore_node_attributes) {
			Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);
			node->setPosition(attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat());
		}
	}
	//We haven't created any Ogre objects, so nothing to return
	return 0;
}

void *SceneParser::handle_quaternion(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	if(top_item.element_name == "skyBox") {
		//Finding a skybox actually adds a SceneNode to the stack.
		Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);
		node->setOrientation(attributes.value("w").toFloat(), attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat());
	}
	else if(top_item.element_name == "node") {
		if (!_ignore_node_attributes) {
			Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);
			node->setOrientation(attributes.value("w").toFloat(), attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat());
		}
	}
	else if(top_item.element_name == "camera") {
		Ogre::Camera* camera = static_cast<Ogre::Camera*>(top_item.object);
		camera->setOrientation(Ogre::Quaternion(attributes.value("w").toFloat(), attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat()));
	}
	//We haven't created any Ogre objects, so nothing to return
	return 0;
}

void *SceneParser::handle_scale(const QXmlAttributes &attributes)
{
	SceneParserItem &top_item = _parent_items.top();
	if(top_item.element_name == "node") {
		if (!_ignore_node_attributes) {
			Ogre::SceneNode* node = static_cast<Ogre::SceneNode*>(top_item.object);
			node->setScale(attributes.value("x").toFloat(), attributes.value("y").toFloat(), attributes.value("z").toFloat());
		}
	}
	//We haven't created any Ogre objects, so nothing to return
	return 0;
}

void *SceneParser::handle_scene(const QXmlAttributes &attributes)
{
	//Removes everything *except* cameras
	//_scene_manager->clearScene();
	return _scene_manager;
}

void *SceneParser::handle_sky_box(const QXmlAttributes &attributes)
{	
	//Extract the attributes while allowing default parameters
	QString material = convert_with_default(attributes.value("material"), "BaseWhiteNoLighting");
	double distance = convert_with_default(attributes.value("distance"), 5000.0);
	bool drawFirst = convert_with_default(attributes.value("drawFirst"), true);
	//Set up the skybox
	_scene_manager->setSkyBox(true, material.toStdString(), distance, drawFirst);
	//Return the skybox node - we may apply rotations to this later.
	return _scene_manager->getSkyBoxNode();
}

bool SceneParser::convert_with_default(const QString& inputString, bool defaultVal)
{
	if(inputString.compare("true") == 0)
		return true;
	if(inputString.compare("false") == 0)
		return false;
	return defaultVal;
}

double SceneParser::convert_with_default(const QString& inputString, double defaultVal)
{
	bool ok = false;
	double retVal = inputString.toDouble(&ok);
	return (ok ? retVal : defaultVal);
}

float SceneParser::convert_with_default(const QString& inputString, float defaultVal)
{
	bool ok = false;
	float retVal = inputString.toFloat(&ok);
	return (ok ? retVal : defaultVal);
}

int SceneParser::convert_with_default(const QString& inputString, int defaultVal)
{
	bool ok = false;
	int retVal = inputString.toInt(&ok);
	return (ok ? retVal : defaultVal);
}

QString SceneParser::convert_with_default(const QString& inputString, const char* defaultVal)
{
	if(inputString.isEmpty() == false)
		return inputString;
	return defaultVal;
}
