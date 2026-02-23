//Gilles Cadet (April 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
//OGRE_END

#include "cymo_zone_manager.h"

#include "cymo_visibility_service_interface.h"
#include "cymo_world.h"
#include "cymo_zone.h"

#include <QDomDocument>
#include <QFile>
#include <QtDebug>

using namespace CYMO;

//ZoneManager

template<>
ZoneManager *Singleton<ZoneManager>::_instance = NULL;

ZoneManager::ZoneManager()
{
}

ZoneManager::~ZoneManager()
{
	for (QHash<QString, Zone *>::iterator it = _zones.begin(); it != _zones.end(); ++it)
		delete it.value();
}

void ZoneManager::add_entity(QString zone_name, Ogre::Entity *entity)
{
	Zone *zone = _zones.value(zone_name, NULL);
	if (!zone) {
		zone = new Zone(zone_name);
		_zones.insert(zone_name, zone);		
	}
	if (_entities.contains(entity)) {
		qWarning() << "[ZoneManager::add_entity] entity " + QString::fromStdString(entity->getName()) + " is already defined";
		return;
	}
	_entities.insert(entity, zone);
	World::instance()->visibility_service()->track_entity(entity);
}

Zone *ZoneManager::get_zone_by_entity(Ogre::Entity *entity) const
{
	return _entities.value(entity);
}

Zone *ZoneManager::get_zone_by_name(const QString &zone_name) const
{
	return _zones.value(zone_name, NULL);
}

void ZoneManager::set_description(QString zone_name, const QString &short_description, const QString &long_description)
{
	Zone *zone = _zones.value(zone_name, NULL);
	if (!zone) {
		zone = new Zone(zone_name);
		_zones.insert(zone_name, zone);		
	}
	zone->_set_description(short_description, long_description);
}

bool ZoneManager::load_from_file(QString file_name)
{
	QDomDocument doc("zone_manager");
	QFile file(file_name);
	if (!file.open(QIODevice::ReadOnly | QFile::Text))
		return false;
	QString err_msg;
	int err_line, err_column;
	if (!doc.setContent(&file, false, &err_msg, &err_line, &err_column)) {
		qWarning() << "[ZoneManager::load_from_file] XML Pare Error: " + err_msg + " @ line " + qNum(err_line) + ", column" + qNum(err_column);
		file.close();
		return false;
	}
	file.close();
	QDomElement docElem = doc.documentElement();
	if (docElem.tagName() == "zones") {
		QDomNode zone_node = docElem.firstChild();
		while(!zone_node.isNull()) {
			QDomElement zone_element = zone_node.toElement(); // try to convert the node to an element.
			if(!zone_element.isNull() && zone_element.tagName() == "zone") {
				QDomNamedNodeMap att = zone_element.attributes();
				QDomNode name_node = att.namedItem("name");
				QDomNode description_node = att.namedItem("description");
				QDomNode long_description_node = att.namedItem("long_description");
				if (!name_node.isNull() && !description_node.isNull()) {
					if (long_description_node.isNull())
						set_description(name_node.toAttr().value(), description_node.toAttr().value());
					else
						set_description(name_node.toAttr().value(), description_node.toAttr().value(), long_description_node.toAttr().value());
				}
			}
			zone_node = zone_node.nextSibling();
		}
	}
	return true;
}