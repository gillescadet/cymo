//Gilles Cadet (October 2009)

#include "cymo_archive.h"

using namespace CYMO;

//ArchiveItem

ArchiveItem::ArchiveItem(const QString &url, const QString &mime) :
_url(url),
_mime(mime)
{
}

ArchiveItem::~ArchiveItem()
{
}

const QString &ArchiveItem::mime() const
{
	return _mime;
}

const QString &ArchiveItem::url() const
{
	return _url;
}

//Archive

Archive::Archive(const QString &name, const QString &type) :
_name(name),
_type(type)
{
}

Archive::~Archive()
{
	for (int i = 0; i < _items.size(); i++)
		delete _items[i];
}

const QString &Archive::name() const
{
	return _name;
}

const QString &Archive::type() const
{
	return _type;
}

ArchiveItem *Archive::add_item(const QString &url, const QString &mime)
{
	ArchiveItem *item = new ArchiveItem(url, mime);
	_items.append(item);
	return item;
}

int Archive::get_item_count() const
{
	return _items.size();
}

ArchiveItem *Archive::get_item(int index) const
{
	Q_ASSERT_X(index >= 0 && index < _items.size(), "Archive::get_item", "not valid index");
	return _items[index];
}

void Archive::remove_item(ArchiveItem *item)
{
	const int index = _items.indexOf(item);
	if (index >= 0)
		_items.remove(index);
}