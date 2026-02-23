//Gilles Cadet (August 2009)

#include "cymo_net_class_factory.h"
#include "cymo_net_class.h"

using namespace CYMO;

//NetClassFactory

NetClassFactory::NetClassFactory() :
_next_class_id(0)
{
}

NetClassFactory::~NetClassFactory() 
{
	QList<NetClass *> all_classes = _classes.values();
	for (int i = 0; i < all_classes.size(); i++)
		delete all_classes[i];
}

NetClass *NetClassFactory::get_class(const QString &class_name)
{
	return _classes.value(class_name, NULL);
}

void NetClassFactory::destroy_class(const QString &class_name)
{
	NetClass *nc = _classes.take(class_name);
	if (!nc) {
		qWarning() << "[NetClassFactory::destroy_class] class " + class_name + " not registred";
		return;
	}
	delete nc;
}

int NetClassFactory::get_class_count() const
{
	return _classes.size();
}

int NetClassFactory::get_object_count() const
{
	int object_count = 0;
	for (QHash<QString, NetClass *>::const_iterator it = _classes.begin(); it != _classes.end(); ++it)
		object_count += (*it)->get_object_count();
	return object_count;
}

//NetClientClassFactory

template<>
NetClientClassFactory *Singleton<NetClientClassFactory>::_instance = NULL;

NetClientClassFactory::NetClientClassFactory()
{
}

NetClientClassFactory::~NetClientClassFactory()
{
}

//NetServerClassFactory

template<>
NetServerClassFactory *Singleton<NetServerClassFactory>::_instance = NULL;

NetServerClassFactory::NetServerClassFactory()
{
}

NetServerClassFactory::~NetServerClassFactory()
{
}
