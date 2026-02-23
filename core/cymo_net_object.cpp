//Gilles Cadet (August 2009)

#include "cymo_net_object.h"
#include "cymo_net_class.h"

#include <QtDebug>
#include <QStringList>

using namespace CYMO;

//#define DEBUG_NET_OBJECT

//NetObject

NetObject::NetObject(const QString &name) :
_nc(NULL),
_main_handle(NULL),
_name(name),
_ref_count(0)
{	
	Q_ASSERT_X(!name.isEmpty(), "NetObject::NetObject", "name can not be empty");
#ifdef DEBUG_NET_OBJECT
	qDebug() << "[NetObject::NetObject] name=" + _name;
#endif
	_short_name = _name.split('/').last();
}

NetObject::~NetObject()
{
#ifdef DEBUG_NET_OBJECT
	qDebug() << "[NetObject::~NetObject] name=" + _name;
#endif
}

void NetObject::attach(NetHandle *nh)
{
	if (!_ref_count) 
		_main_handle = nh;
	_ref_count++;
	on_attach(nh);
}

void NetObject::detach(NetHandle *nh)
{
	Q_ASSERT_X(_ref_count > 0, "NetObject::NetObject", "invalid _ref_count");
	on_detach(nh);
	if (_ref_count-- == 1)
		_nc->destroy_object(this);
}

NetClass *NetObject::get_class() 
{
	Q_ASSERT_X(_nc != NULL, "NetObject::NetObject", "class can not be NULL");
	return _nc;
}

NetHandle *NetObject::get_main_handle()
{
	Q_ASSERT_X(_main_handle != NULL, "NetObject::NetObject", "class can not be NULL");
	return _main_handle;
}

const QString &NetObject::get_name() const
{
	return _name;
}

int NetObject::on_error(int error_code, const QByteArray &error_str)
{
	qWarning() << "[NetObject::on_error] " + _name + ", ERROR #"  + qNum(error_code) + ", " + error_str; 
	return 0;
}