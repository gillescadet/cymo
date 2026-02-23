//Gilles Cadet (October 2009)

#ifndef CYMO_ARCHIVE_MANAGER_H
#define CYMO_ARCHIVE_MANAGER_H

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QHash>
#include <QList>
#include <QSet>
#include <QSize>
#include <QString>

class QDomElement;

namespace CYMO
{

	class Archive;
	class ArchiveItem;
	class KeyValueList;

	//ArchiveListener
	class CYMO_CORE_API ArchiveListener
	{
	public:
		virtual bool update_item(ArchiveItem *item, QString &new_url) { return false; }
	};

	//ArchiveMime
	class CYMO_CORE_API ArchiveMime
	{
	public:
		ArchiveMime(const QString &a_name, const QString &a_class_name) : name(a_name), class_name(a_class_name) {}

	public:
		const QString name;
		const QString class_name;
	};

	//ArchiveManager
	class CYMO_CORE_API ArchiveManager : public Singleton<ArchiveManager>
	{
	public:
		typedef QList<const Archive *> ArchiveList;

	public:
		void add_listener(ArchiveListener *listener);		
		void clear();
		Archive *create_archive(const QString &name, const QString &type);
		int date_to_ms(const QString &date) const;
		void destroy_archive(Archive *archive);
		Archive *get_archive_by_name(const QString &name);
		const ArchiveList *get_archives_by_type(const QString &type);
		int get_archive_count() const;
		Archive *get_first_archive();
		const ArchiveMime *get_mime(const QString mime) { return _mimes.value(mime, NULL); }
		Archive *get_next_archive();		
		bool load_from_file(const QString &file_name);
		void remove_listener(ArchiveListener *listener);
		QSize string_to_size(const QString &str_size) const;

	private:
		ArchiveManager();
		virtual ~ArchiveManager();

	private:
		bool _load_from_file(const QString &file_name);
		void _read_property(KeyValueList *key_value_list, QDomElement &item_element);

	private:
		QHash<QString, Archive *> _archives;
		QHash<QString, Archive *>::iterator _it_archive;
		QHash<QString, ArchiveList *> _types;
		QHash<QString, KeyValueList *> _profiles;
		QHash<QString, ArchiveMime *> _mimes;
		QSet<QString> _built_in_item_attributes;
		QSet<ArchiveListener *> _listeners;
		int _archive_count;

		friend class Singleton<ArchiveManager>;
	};

}

#endif //CYMO_ARCHIVE_MANAGER_H