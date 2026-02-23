//Gilles Cadet (April 2010)

#ifndef CYMO_ZONE_MANAGER_H
#define CYMO_ZONE_MANAGER_H

#include "cymo_precompiler.h"

#include "cymo_singleton.h"

#include <QHash>

namespace Ogre
{
	class Entity;
}

namespace CYMO
{

	class Zone;

	//ZoneManager
	class ZoneManager : public Singleton<ZoneManager>
	{
	public:
		void add_entity(QString zone_name, Ogre::Entity *entity);
		Zone *get_zone_by_entity(Ogre::Entity *entity) const;
		Zone *get_zone_by_name(const QString &zone_name) const;
		bool load_from_file(QString file_name);
		void set_description(QString zone_name, const QString &short_description, const QString &long_description = QString());
		//void set_type(QString zone_name, ZoneType type);
	
	private:
		ZoneManager();
		virtual ~ZoneManager();

	private:
		QHash<Ogre::Entity *, Zone *> _entities;
		QHash<QString, Zone *> _zones;

		friend class Singleton<ZoneManager>;
	};

}

#endif //CYMO_ZONE_MANAGER_H