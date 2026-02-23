//Gilles Cadet (May 2010)

#include "cymo_flight_manager.h"
#include "cymo_flight.h"

#include <QDomDocument>
#include <QFile>
#include <QtDebug>
#include <QXmlStreamWriter>

using namespace CYMO;

//FlightManager

template<>
FlightManager *Singleton<FlightManager>::_instance = NULL;

FlightManager::FlightManager()
{
}

FlightManager::~FlightManager()
{
	for (QHash<QString, Flight *>::iterator it = _flights.begin(); it != _flights.end(); ++it)
		delete it.value();
}

Flight *FlightManager::create_flight(const QString &name)
{
	if (_flights.contains(name)) {
		qWarning() << "[FlightManager::create_flight] a flight named " + name + " already exist";
		return NULL;
	}
	Flight *flight = new Flight(name);
	_flights.insert(name, flight);
	return flight;
}

Flight *FlightManager::get_flight_by_name(const QString &name)
{
	return _flights.value(name, NULL);
}

FlightManager::Iterator FlightManager::get_flight_iterator()
{
	Iterator it;
	it.init(_flights.begin(), _flights.end());
	return it;
}

Flight *FlightManager::get_next_flight(Iterator &it)
{
	if (it.has_next())
		return it.next<Flight *>();
	return NULL;
}

int FlightManager::get_flight_count() const
{
	return _flights.size();
}

bool FlightManager::save_to_file(QString file_name) const
{
	QFile file(file_name);
	if (!file.open(QFile::WriteOnly | QFile::Text))
		return false;	
	QXmlStreamWriter stream(&file);
	stream.setAutoFormatting(true);
	stream.writeStartDocument(); {
		stream.writeStartElement("flights"); {
			for (QHash<QString, Flight *>::const_iterator it = _flights.begin(); it != _flights.end(); ++it) {
				Flight *flight = it.value();
				stream.writeStartElement("flight"); {
					stream.writeAttribute("name", flight->name());
					for (int i = 0; i < flight->get_point_count(); i++) {
						stream.writeStartElement("point"); {
							const Ogre::Vector3 &position = flight->get_position(i);
							const Ogre::Quaternion &orientation = flight->get_orientation(i);
							stream.writeAttribute("px", qNum(position.x));
							stream.writeAttribute("py", qNum(position.y));
							stream.writeAttribute("pz", qNum(position.z));
							stream.writeAttribute("qw", qNum(orientation.w));
							stream.writeAttribute("qx", qNum(orientation.x));
							stream.writeAttribute("qy", qNum(orientation.y));
							stream.writeAttribute("qz", qNum(orientation.z));
						} stream.writeEndElement();
					}
				} stream.writeEndElement();
			}		
		} stream.writeEndElement();
	} stream.writeEndDocument();
	file.close();
	return true;
}

bool FlightManager::load_from_file(QString file_name)
{
	QDomDocument doc("flight_manager");
	QFile file(file_name);
	if (!file.open(QIODevice::ReadOnly | QFile::Text))
		return false;
	QString err_msg;
	int err_line, err_column;
	if (!doc.setContent(&file, false, &err_msg, &err_line, &err_column)) {
		qWarning() << "[FlightManager::load_from_file] XML Parse Error: " + err_msg + " @ line " + qNum(err_line) + ", column" + qNum(err_column);
		file.close();
		return false;
	}
	file.close();
	QDomElement docElem = doc.documentElement();
	if (docElem.tagName() == "flights") {
		QDomNode flight_node = docElem.firstChild();
		while (!flight_node.isNull()) {
			QDomElement flight_element = flight_node.toElement(); // try to convert the node to an element.
			if (!flight_element.isNull() && flight_element.tagName() == "flight") {
				QDomNamedNodeMap att = flight_element.attributes();
				QDomNode name_node = att.namedItem("name");
				if (!name_node.isNull()) {
					const QString flight_name = name_node.toAttr().value();
					Flight *flight = create_flight(flight_name);
					if (!flight)
						qDebug() << "[FlightManager::load_from_file] unable to create flight " + flight_name;
					else {
						QDomNode point_node = flight_element.firstChild();
						while (!point_node.isNull()) {
							QDomElement point_element = point_node.toElement(); // try to convert the node to an element.
							if (!point_element.isNull() && point_element.tagName() == "point") {
								QDomNamedNodeMap point_att = point_element.attributes();
								QDomNode px_node = point_att.namedItem("px");
								QDomNode py_node = point_att.namedItem("py");
								QDomNode pz_node = point_att.namedItem("pz");
								QDomNode qx_node = point_att.namedItem("qx");
								QDomNode qy_node = point_att.namedItem("qy");
								QDomNode qz_node = point_att.namedItem("qz");
								QDomNode qw_node = point_att.namedItem("qw");
								if (!px_node.isNull() && !py_node.isNull() && !pz_node.isNull() &&
									!qx_node.isNull() && !qy_node.isNull() && !qz_node.isNull() && !qw_node.isNull()) {
										Ogre::Vector3 position(
											px_node.toAttr().value().toFloat(), 
											py_node.toAttr().value().toFloat(), 
											pz_node.toAttr().value().toFloat());
										Ogre::Quaternion orientation(
											qw_node.toAttr().value().toFloat(),
											qx_node.toAttr().value().toFloat(), 
											qy_node.toAttr().value().toFloat(), 
											qz_node.toAttr().value().toFloat());
										flight->add_point(position, orientation);
								}								
							}
							point_node = point_node.nextSibling();
						}
					}
				}
			}
			flight_node = flight_node.nextSibling();
		}
	}
	return true;
}