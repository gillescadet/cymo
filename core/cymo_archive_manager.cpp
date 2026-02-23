#include "cymo_archive_manager.h"

#include "cymo_archive.h"
#include "cymo_net_handle.h"

#include <QtDebug>
#include <QCoreApplication>
#include <QDomDocument>
#include <QFile>
#include <QStringList>
#include <QUrl>
#include <QXmlStreamWriter>

using namespace CYMO;

//ArchiveManager

template<>
ArchiveManager *Singleton<ArchiveManager>::_instance = NULL;

ArchiveManager::ArchiveManager() : 
_archive_count(0)
{
	_built_in_item_attributes.insert("width");
	_built_in_item_attributes.insert("height");
	_built_in_item_attributes.insert("byte_count");
	_it_archive = _archives.begin();
}

ArchiveManager::~ArchiveManager()
{
	clear();
}

Archive *ArchiveManager::create_archive(const QString &name, const QString &type)
{
	QHash<QString, Archive *>::iterator it = _archives.find(name);
	if (it != _archives.end()) {
		qWarning() << "Archive " + name + " already exist";
		return NULL;
	}
	Archive *archive = new Archive(name, type);
	_archives.insert(name, archive);
	_archive_count++;
	QHash<QString, ArchiveList * >::iterator it_type = _types.find(type);
	ArchiveList *type_list;
	if (it_type == _types.end()) {
		type_list = new ArchiveList;
		_types.insert(type, type_list);
	}
	else type_list = it_type.value();
	type_list->append(archive);
	return archive;
}

void ArchiveManager::destroy_archive(Archive *archive)
{
	QHash<QString, Archive *>::iterator it = _archives.find(archive->name());
	if (it == _archives.end())
		return;
	_archives.erase(it);	
	QHash<QString, ArchiveList *>::iterator it_type = _types.find(archive->type());
	if (it_type == _types.end())
		qWarning() << "Type list " + archive->type() + " not found for existing archive";
	else 
		it_type.value()->removeOne(archive);
	delete archive;
	_archive_count--;
}

Archive *ArchiveManager::get_archive_by_name(const QString &name)
{
	QHash<QString, Archive *>::iterator it = _archives.find(name);
	if (it != _archives.end())
		return it.value();
	return NULL;
}

const ArchiveManager::ArchiveList *ArchiveManager::get_archives_by_type(const QString &type)
{
	QHash<QString, ArchiveList * >::iterator it_type = _types.find(type);
	ArchiveList *type_list;
	if (it_type != _types.end())
		return it_type.value();
	return NULL;
}

int ArchiveManager::get_archive_count() const
{
	return _archive_count;
}

//Gilles Cadet (October 2009)
//TODO: check if thread-safety is needed
Archive *ArchiveManager::get_first_archive()
{
	_it_archive = _archives.begin();
	return get_next_archive();
}

//Gilles Cadet (October 2009)
//TODO: check if thread-safety is needed
Archive *ArchiveManager::get_next_archive()
{
	if (_it_archive != _archives.end())
		return (_it_archive++).value();
	return NULL;
}

void ArchiveManager::_read_property(KeyValueList *key_value_list, QDomElement &item_element)
{
	QDomNamedNodeMap att = item_element.attributes();
	QDomNode name_node = att.namedItem("name");
	QDomNode value_node = att.namedItem("value");
	if (!name_node.isNull() && !value_node.isNull())
		key_value_list->insert(name_node.toAttr().value(), value_node.toAttr().value());
}

bool ArchiveManager::load_from_file(const QString &file_name)
{
	clear();
	return _load_from_file(file_name);
}

bool ArchiveManager::_load_from_file(const QString &file_name)
{	
	QDomDocument doc("archive_manager");
	QFile file(file_name);
	if (!file.open(QIODevice::ReadOnly | QFile::Text))
		return false;
	QString err_msg;
	int err_line, err_column;
	if (!doc.setContent(&file, false, &err_msg, &err_line, &err_column)) {
		qWarning() << "[ArchiveManager::load_from_file] XML Pare Error: " + err_msg + " @ line " + qNum(err_line) + ", column" + qNum(err_column);
		file.close();
		return false;
	}
	file.close();
	QDomElement docElem = doc.documentElement();
	if (docElem.tagName() == "archives") {
		QDomNode archive_node = docElem.firstChild();
		while(!archive_node.isNull()) {
			QDomElement archive_element = archive_node.toElement(); // try to convert the node to an element.
			if(!archive_element.isNull()) {
				if (archive_element.tagName() == "mime") {
					QDomNamedNodeMap att = archive_element.attributes();
					QDomNode name_node = att.namedItem("name");
					QDomNode class_node = att.namedItem("class");
					if (!name_node.isNull() && !class_node.isNull()) {
						const QString mime_name = name_node.toAttr().value();
						ArchiveMime *mime = _mimes.value(mime_name, NULL);
						if (!mime) {
							mime = new ArchiveMime(mime_name, class_node.toAttr().value());
							_mimes.insert(mime_name, mime);
						}
					}
				}
				else if (archive_element.tagName() == "profile") {
					QDomNamedNodeMap att = archive_element.attributes();
					QDomNode name_node = att.namedItem("name");
					if (!name_node.isNull()) {
						const QString profile_name = name_node.toAttr().value();
						KeyValueList *key_value_list = _profiles.value(profile_name, NULL);
						if (!key_value_list) {
							key_value_list = new KeyValueList;
							_profiles.insert(profile_name, key_value_list);
						}
						QDomNode property_node = archive_node.firstChild();
						while(!property_node.isNull()) {
							QDomElement property_element = property_node.toElement(); // try to convert the node to an element.
							if (!property_element.isNull() && property_element.tagName() == "property")
								_read_property(key_value_list, property_element);
							property_node = property_node.nextSibling();
						}
					}
				}
				else if (archive_element.tagName() == "include") {
					QDomNamedNodeMap att = archive_element.attributes();
					QDomNode url_node = att.namedItem("url");
					if (!url_node.isNull()) {
						QString include_name = url_node.toAttr().value(); 
						QUrl include_url(url_node.toAttr().value());
						QString absolute_name;
						if (include_url.scheme().isEmpty())
							absolute_name = QCoreApplication::applicationDirPath() + include_name;
						else
							absolute_name = include_name;
						_load_from_file(absolute_name);
					}
				}
				else if (archive_element.tagName() == "archive") {
					QDomNamedNodeMap att = archive_element.attributes();
					QDomNode name_node = att.namedItem("name");
					QDomNode type_node = att.namedItem("type");
					if (!name_node.isNull() && !type_node.isNull()) {
						Archive *archive = create_archive(name_node.toAttr().value(), type_node.toAttr().value());
						if (archive) {
							QDomNode item_node = archive_node.firstChild();
							while(!item_node.isNull()) {
								QDomElement item_element = item_node.toElement(); // try to convert the node to an element.
								if(!item_element.isNull()) {
									if (item_element.tagName() == "property")
										_read_property(&archive->properties(), item_element);
									else if (item_element.tagName() == "item") {
										QDomNamedNodeMap att = item_element.attributes();
										QDomNode url_node = att.namedItem("url");
										QDomNode mime_node = att.namedItem("mime");
										QDomNode profile_node = att.namedItem("profile");
										if (!url_node.isNull() && !mime_node.isNull()) {
											const QString mime_name = mime_node.toAttr().value();
											QString item_url = url_node.toAttr().value();
#if 1
											QUrl url(item_url);
											if (url.scheme() == NetHandle::SCHEME && url.queryItemValue("class").isEmpty()) {
												ArchiveMime *mime = _mimes.value(mime_name, NULL);
												if (mime) {
													url.addQueryItem("class", mime->class_name);
													item_url = url.toString();
												}
											}
#endif
											ArchiveItem *item = archive->add_item(item_url, mime_name);
											for (int i = 0; i < att.count(); i++) { //built-in property attributes
												QDomNode att_node = att.item(i);
												if (!att_node.isNull() && _built_in_item_attributes.contains(att_node.nodeName()))
													item->properties().insert(att_node.nodeName(), att_node.toAttr().value());
											}
											QDomNode property_node = item_node.firstChild();
											while(!property_node.isNull()) { //property in sub nodes
												QDomElement property_element = property_node.toElement(); // try to convert the node to an element.
												if(!property_element.isNull() && property_element.tagName() == "property")
													_read_property(&item->properties(), property_element);
												property_node = property_node.nextSibling();
											}
											if (!profile_node.isNull()) { //property herited from profile
												KeyValueList *key_value_list = _profiles.value(profile_node.toAttr().value(), NULL);
												for (KeyValueList::const_iterator it = key_value_list->begin(); it != key_value_list->end(); ++it)
													item->properties().insert(it.key(), it.value());
											}
											for (QSet<ArchiveListener *>::iterator it = _listeners.begin(); it != _listeners.end(); ++it) { //call listeners 
												QString new_string;
												if ((*it)->update_item(item, new_string))
													item->_url = new_string;
											}
										}
									}
								}
								item_node = item_node.nextSibling();
							}
						}
					}
				}
			}
			archive_node = archive_node.nextSibling();
		}
	}
	return true;
}

void ArchiveManager::clear()
{
	//archives
	QList<Archive *> all_archives = _archives.values();
	for (QList<Archive *>::iterator it = all_archives.begin(); it != all_archives.end(); it++)
		delete *it;
	_archives.clear();
	_archive_count = 0;
	//types
	QList<ArchiveList *> all_type_lists = _types.values();
	for (QList<ArchiveList *>::iterator it = all_type_lists.begin(); it != all_type_lists.end(); it++)
		delete *it;
	_types.clear();
	//profiles
	QList<KeyValueList *> all_key_value_lists = _profiles.values();
	for (int i = 0; i < all_key_value_lists.size(); i++)
		delete all_key_value_lists[i];
	_profiles.clear();
	//mimes
	QList<ArchiveMime *> all_mimes = _mimes.values();
	for (int i = 0; i < all_mimes.size(); i++)
		delete all_mimes[i];
	_mimes.clear();	
}

int ArchiveManager::date_to_ms(const QString &date) const
{
	if (date.isEmpty())
		return -1;
	bool simple_format = true;
	int unity = 1000;
	QChar last_car = date[date.size()-1];
	if (last_car == 's')
		unity *= 1;
	else if (last_car == 'm')
		unity *= 60;
	else if (last_car == 'h')
		unity *= 3600;
	else 
		simple_format = false;
	if (simple_format)
		return date.left(date.size()-1).toInt() * unity;
	QStringList hour_and_minute_and_second = date.split(":");
	switch (hour_and_minute_and_second.size()) {
		case 0:
		case 1: //second
			return date.left(date.size()-1).toInt() * unity;
		case 2: //minute + second
			return (hour_and_minute_and_second[0].toInt() * 60 + hour_and_minute_and_second[1].toInt()) * unity;
		case 3: //hour + minute + second
			return (hour_and_minute_and_second[0].toInt() * 3600 + hour_and_minute_and_second[1].toInt() * 60 + hour_and_minute_and_second[2].toInt()) * unity;
	}
	qWarning() << "[ArchiveManager::date_to_ms] bad date format";
	return -1;
}

QSize ArchiveManager::string_to_size(const QString &str_size) const
{
	QStringList width_and_height = str_size.split("x");
	if (width_and_height.size() <= 1)
		return QSize(str_size.toInt(), str_size.toInt());
	if (width_and_height.size() == 2)
		return QSize(width_and_height[0].toInt(), width_and_height[1].toInt());
	qWarning() << "[ArchiveManager::string_to_size] bad size format";
	return QSize();
}

void ArchiveManager::add_listener(ArchiveListener *listener)
{
	_listeners.insert(listener);
}

void ArchiveManager::remove_listener(ArchiveListener *listener)
{
	_listeners.remove(listener);
}