//Gilles Cadet (August 2009)

#ifndef CYMO_SCENE_PARSER_H
#define CYMO_SCENE_PARSER_H

#include "cymo_precompiler.h"

#include "cymo_key_value_list.h"

#include <QHash>
#include <QStack>
#include <QXmlDefaultHandler>

#include "OgreColourValue.h"

namespace Ogre
{
	class Camera;
	class Entity;
	class Light;
	class SceneManager;
	class SceneNode;
}

namespace CYMO
{

	class Mirror;

	//SceneParserItem
	class SceneParserItem
	{
	
	public:
		enum Flag
		{
			F_NODE_TEMPLATE	= 1<<0,
			F_MIRROR		= 1<<1,
			F_PATH			= 1<<2
		};


	public:
		SceneParserItem() {}
		SceneParserItem(const QString &a_element_name, void *a_object, int a_flag = 0) : element_name(a_element_name), object(a_object), flag(a_flag) {}

	public:
		SceneParserItem &operator=(const SceneParserItem &other)
		{
			element_name = other.element_name;
			object = other.object;
			flag = other.flag;
			return *this;
		}

	public:
		QString element_name;
		void *object;
		int flag;

	};

	//SceneParser
	class SceneParser : public QXmlDefaultHandler
	{
	
		typedef void * (SceneParser::*HANDLE) ( const QXmlAttributes &attributes );

	public:
		SceneParser(Ogre::SceneManager* sceneManager);

	public: //overriden from QXmlDefaultHandler
		virtual bool startElement(const QString &, const QString &, const QString& qName, const QXmlAttributes &attributes);
		virtual bool endElement(const QString &, const QString &, const QString& qName);

	protected:
		void *handle_camera(const QXmlAttributes &attributes);
		void *handle_checkpoint(const QXmlAttributes &attributes);
		void *handle_clipping(const QXmlAttributes &attributes);
		void *handle_colour_ambient(const QXmlAttributes &attributes);
		void *handle_colour_background(const QXmlAttributes &attributes);
		void *handle_colour_diffuse(const QXmlAttributes &attributes);
		void *handle_colour_specular(const QXmlAttributes &attributes);
		void *handle_entity(const QXmlAttributes &attributes);
		void *handle_environment(const QXmlAttributes &attributes);
		void *handle_node_template(const QXmlAttributes &attributes);
		void *handle_light(const QXmlAttributes &attributes);
		void *handle_look_target(const QXmlAttributes &attributes);
		void *handle_mirror(const QXmlAttributes &attributes);
		void *handle_node(const QXmlAttributes &attributes);
		void *handle_nodes(const QXmlAttributes &attributes);
		void *handle_normal(const QXmlAttributes &attributes);
		void *handle_path(const QXmlAttributes &attributes);
		void *handle_position(const QXmlAttributes &attributes);
		void *handle_quaternion(const QXmlAttributes &attributes);
		void *handle_scale(const QXmlAttributes &attributes);
		void *handle_scene(const QXmlAttributes &attributes);
		void *handle_sky_box(const QXmlAttributes &attributes);
		void *handle_sky(const QXmlAttributes &attributes);
		void *handle_terrain(const QXmlAttributes &attributes);
		void *handle_vertex(const QXmlAttributes &attributes);
		void *handle_water(const QXmlAttributes &attributes);

	protected:
		bool convert_with_default(const QString& inputString, bool defaultVal);
		double convert_with_default(const QString& inputString, double defaultVal);
		float convert_with_default(const QString& inputString, float defaultVal);
		int convert_with_default(const QString& inputString, int defaultVal);
		QString convert_with_default(const QString& inputString, const char* defaultVal);
		
	private:
		Ogre::SceneManager* _scene_manager;
		QStack<SceneParserItem> _parent_items;
		QHash<QString, HANDLE> _handles;
		Mirror *_current_mirror;
		QVector<Ogre::Vector3> _current_path;
		bool _ignore_node_attributes;
	};

}

#endif //CYMO_SCENE_PARSER_H