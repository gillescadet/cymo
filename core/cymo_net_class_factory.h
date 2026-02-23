//Gilles Cadet (August 2009)

#ifndef CYMO_NET_CLASS_FACTORY_H
#define CYMO_NET_CLASS_FACTORY_H

#include "cymo_core.h"
#include "cymo_singleton.h"

#include <QHash>
#include <QtDebug>
#include <QVector>

namespace CYMO
{

	class NetClass;
	template <class NET_OBJECT>
	class NetClassSpecific;
	
	//NetClassFactory
	class CYMO_CORE_API NetClassFactory
	{
	protected:
		NetClassFactory();
		virtual ~NetClassFactory();

	public:
		NetClass *get_class(const QString &class_name);
		int get_class_count() const;
		int get_object_count() const;
		template <class NET_OBJECT>
		NetClassSpecific<NET_OBJECT> *create_class(const QString &class_name)
		{
			if (get_class(class_name)) {
				qWarning() << "[NetClassFactory::create_class] class " + class_name + " already registred";
				return NULL;	
			}
			NetClassSpecific<NET_OBJECT> *net_class = new NetClassSpecific<NET_OBJECT>(class_name);
			_classes.insert(class_name, net_class);
			return net_class;
		}
		void destroy_class(const QString &class_name);

	private:
		QHash<QString, NetClass *> _classes;
		int _next_class_id;
	};

	//NetClientClassFactory
	class CYMO_CORE_API NetClientClassFactory : public Singleton<NetClientClassFactory>, public NetClassFactory
	{
	private:
		NetClientClassFactory();
		virtual ~NetClientClassFactory();

		friend class Singleton<NetClientClassFactory>;
	};

	//NetServerClassFactory
	class CYMO_CORE_API NetServerClassFactory : public Singleton<NetServerClassFactory>, public NetClassFactory
	{
	private:
		NetServerClassFactory();
		virtual ~NetServerClassFactory();

		friend class Singleton<NetServerClassFactory>;
	};

}

#endif //CYMO_NET_CLASS_FACTORY_H