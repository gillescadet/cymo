//Gilles Cadet (October 2009)

#ifndef CYMO_ARCHIVE_H
#define CYMO_ARCHIVE_H

#include "cymo_core.h"
#include "cymo_key_value_list.h"

#include <QString>
#include <QVector>

namespace CYMO
{

	//ArchiveItem
	class CYMO_CORE_API ArchiveItem
	{
	public:
		const QString &mime() const;
		const KeyValueList &properties() const { return _properties; }
		KeyValueList &properties() { return _properties; }
		const QString &url() const;

	private:
		ArchiveItem(const QString &url, const QString &mime);
		virtual ~ArchiveItem();

	private:
		QString _mime;
		QString _url;		
		KeyValueList _properties;

		friend class Archive;
		friend class ArchiveManager;
	};
	
	//Archive
	class CYMO_CORE_API Archive
	{
	public:
		const QString &name() const;
		const QString &type() const;
		ArchiveItem *add_item(const QString &url, const QString &mime);
		int get_item_count() const;
		ArchiveItem *get_item(int index) const;	
		const KeyValueList &properties() const { return _properties; }
		KeyValueList &properties() { return _properties; }
		void remove_item(ArchiveItem *item);

	private:
		Archive(const QString &name, const QString &type);
		virtual ~Archive();

	private:
		QString _name;
		QString _type;
		QVector<ArchiveItem *> _items;
		KeyValueList _properties;

		friend class ArchiveManager;
	};

}

#endif //CYMO_ARCHIVE_H