//Gilles Cadet (August 2009)

#include "cymo_net_class.h"
#include "cymo_net_object.h"

#include <QtDebug>

//#define DEBUG_NET_CLASS

using namespace CYMO;

NetClass::NetClass(const QString &name) : 
_name(name)
{
}

NetClass::~NetClass()
{
	for (int i = 0; i < _callbacks.size(); i++)
		delete _callbacks[i];
	_callbacks.clear();
	_callback_names.clear();
	QList<NetMethod *> all_methods = _methods.values();
	for (int i = 0; i < all_methods.size(); i++)
		delete all_methods[i];
	_methods.clear();
	QList<NetObject *> objects = _objects.values();
	for (int i = 0; i < objects.size(); i++)
		delete objects[i];	
}

NetObject *NetClass::get_object(const QString &name)
{
	return _objects.value(name, NULL);
}

NetObject *NetClass::create_object(const QString &name)
{
	if (_objects.contains(name)) {
		qWarning() << "NetClass::create_object: object " + name + " already created";
		return NULL;
	}	
	NetObject *object = new_object(name);
	object->_nc = this;
	_objects.insert(name, object);
	return object;
}

void NetClass::destroy_object(NetObject *object)
{
	Q_ASSERT_X(object, "NetClass::destroy_object", "object is NULL");
	_objects.remove(object->name());
	delete object;
}

NetCallbackBase *NetClass::get_callback(const QByteArray &name) const
{
	return _callback_names.value(name, NULL);
}

NetCallbackBase *NetClass::get_callback(int index) const
{
	if (index >= 0 && index < _callbacks.size())
		return _callbacks[index];
	return NULL;
}

QByteArray NetClass::make_signature(const QString &name, const QStringList &types)
{
	QByteArray sig(name.toAscii() + "(");
	for (int i = 0; i < types.size(); i++) {
		if (i) sig += ",";
		sig += types[i];
	}
	sig += ")";
	sig = QMetaObject::normalizedSignature(sig);
#ifdef DEBUG_NET_CLASS
	qDebug() << "signature: " + sig;
#endif
	return sig;
}

void NetClass::_add_callback(const QString &name, const QStringList &types, NetCallbackBase *callback)
{
	QByteArray signature = make_signature(name, types);
	_callbacks.append(callback);
	if (_callback_names.contains(signature))
		qWarning() << "[NetClass::_add_callback] Callback " + signature + " is already defined";
	else {
		callback->update(_callbacks.size()-1);
		_callback_names.insert(signature, callback);
	}
}

NetMethod *NetClass::register_method(const QByteArray &signature, int index, NetPriority np, NetReliability nr, bool use_timestamp)
{
	QMutexLocker l(&_mutex_method);
	QHash<QByteArray, NetMethod *>::iterator it = _methods.find(signature);
	NetMethod *method;
	if (it != _methods.end()) {
		method = it.value();
		method->update(index, np, nr, use_timestamp);
		qDebug() << "[NetClass::register_method] Update method[" + qNum(index) + "] " + signature +
			", priority " + qNum(np) +
			", reliability " + qNum(nr) +
			", use_timestamp " + qNum(use_timestamp);
	}
	else {
		method = new NetMethod(index, np, nr, use_timestamp);
		_methods.insert(signature, method);
		qDebug() << "[NetClass::register_method] Register method[" + qNum(index) + "] " + signature +
			", priority " + qNum(np) +
			", reliability " + qNum(nr) +
			", use_timestamp " + qNum(use_timestamp);
	}
	return method;
}

NetMethod *NetClass::get_method(const QByteArray &signature)
{
	QMutexLocker l(&_mutex_method);
	return _methods.value(signature, NULL);
}

int NetClass::get_object_count() const
{
	return _objects.size();
}