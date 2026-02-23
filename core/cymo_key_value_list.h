//Gilles Cadet (November 2009)

#ifndef CYMO_KEY_VALUE_LIST_H
#define CYMO_KEY_VALUE_LIST_H

#include "cymo_core.h"

#include <QMap>
//#include <QHash>

#include <QString>

namespace CYMO
{

	//KeyValueList
	class CYMO_CORE_API KeyValueList : public QMap<QString, QString>
	//class CYMO_CORE_API KeyValueList : public QHash<QString, QString>
	{
	public:
		KeyValueList();
		KeyValueList(const QString &key, const QString &value);

	public:
		void from_data(const QByteArray &data);
		void from_string(const QByteArray &keys);
		QByteArray to_data() const;		
		QByteArray to_string() const;		

	public:
		void _debug(const QString &debug_title) const;

	};

}

#endif //CYMO_KEY_VALUE_LIST_H