//Gilles Cadet (April 2010)

#ifndef CYMO_ZONE_H
#define CYMO_ZONE_H

#include "cymo_precompiler.h"

#include <QString>

namespace CYMO
{

	//ZoneHandler
	class ZoneHandler
	{
	public:
		virtual QString get_description() = 0;
		virtual QString get_long_description() = 0;
	};
	
	//Zone
	class Zone
	{
	public:
		const QString &name() const { return _name; }
		QString description();
		QString long_description();		
		void set_handler(ZoneHandler *handler) { _handler = handler; }
	
	private:
		Zone(const QString name);
		virtual ~Zone();

	private:
		void _set_description(const QString &short_description, const QString &long_description = QString());

	private:
		const QString _name;
		QString _short_description;
		QString _long_description;	
		ZoneHandler *_handler;

		friend class ZoneManager;
	};

}

#endif //CYMO_ZONE_H