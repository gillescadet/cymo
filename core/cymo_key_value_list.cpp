//Gilles Cadet (November 2009)

#include "cymo_key_value_list.h"

#include <QtDebug>
#include <QList>
#include <QPair>
#include <QUrl>

using namespace CYMO;

//KeyValueList

KeyValueList::KeyValueList()
{
}

KeyValueList::KeyValueList(const QString &key, const QString &value)
{
	insert(key, value);
}

QByteArray KeyValueList::to_data() const
{
	QVector<char> data;
	for (KeyValueList::const_iterator it = begin(); it != end(); ++it) {
		for (int i = 0; i < it.key().size(); i++)
			data.append(it.key()[i].toAscii());
		data.append(1);
		for (int i = 0; i < it.value().size(); i++)
			data.append(it.value()[i].toAscii());
		data.append(2);
	}
	return QByteArray(data.data(), data.size());
}

void KeyValueList::from_data(const QByteArray &data)
{
	clear();
	QList<QByteArray> records = data.split(2);
	for (int i = 0; i < records.size(); i++) {
		QList<QByteArray> key_value = records[i].split(1);
		if (key_value.size() == 2)			
			insert(QString::fromAscii(key_value[0].data(), key_value[0].size()), QString::fromAscii(key_value[1].data(), key_value[1].size()));
	}
}

QByteArray KeyValueList::to_string() const
{
	QUrl url;
	for (KeyValueList::const_iterator it = begin(); it != end(); ++it)
		url.addQueryItem(it.key(), it.value());
	return url.encodedQuery();
}

void KeyValueList::from_string(const QByteArray &keys)
{
	clear();
	QUrl url;
	url.setEncodedQuery(keys);
	QList<QPair<QString, QString> > key_list = url.queryItems();
	for (QList<QPair<QString, QString> >::const_iterator it = key_list.begin(); it != key_list.end(); ++it)
		insert((*it).first, (*it).second);
}

void KeyValueList::_debug(const QString &debug_title) const
{
	if (debug_title.isEmpty())
		qDebug() << "KeyValueList: " + qNum(size()) + " items";
	else
		qDebug() << debug_title + ": " + qNum(size()) + " items";
	for (KeyValueList::const_iterator it = begin(); it != end(); ++it)
		qDebug() << " - " + it.key() + "=\"" + it.value() + "\"";
}