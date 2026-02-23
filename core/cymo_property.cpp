//Gilles Cadet (November 2009)

#include "cymo_property.h"

#include <QBuffer>
#include <QDataStream>

using namespace CYMO;

//PropertyBag

PropertyBag::PropertyBag() : 
_updates(0)
{
}

void PropertyBag::reset()
{
	_updates = 0;
}

void PropertyBag::touch()
{
	_updates = (1 << _properties.size()) - 1;
}

bool PropertyBag::updated() const
{
	return _updates;
}

void PropertyBag::add(PropertyBase &property)
{
	Q_ASSERT_X(_properties.size() < 32, "PropertyBag::_add", "max property count reached");	
	_properties.append(&property);
	property._bag = this;
	property._index = _properties.size()-1;
}

bool PropertyBag::_updated(unsigned char property_index) const
{
	return _updates & (1 << property_index);
}

void PropertyBag::_reset(unsigned char property_index)
{
	_updates &= ~(1 << property_index);
}

void PropertyBag::_touch(unsigned char property_index)
{
	_updates |= 1 << property_index;
}

QByteArray PropertyBag::to_updated_data()
{
	if (!_updates)
		return QByteArray();
	QByteArray ba;
	QBuffer buf_out(&ba);
	QDataStream ds(&buf_out);
	buf_out.open(QIODevice::WriteOnly);
	for (int i = 0, mask = 1; i < _properties.size(); i++, mask <<= 1) { //pack all updated properties
		if (_updates & mask) {
			ds << (unsigned char)i; //property index
			_properties[i]->write_to_stream(ds); //property value
		}
	}
	return ba;
} 

void PropertyBag::from_updated_data(QByteArray &ba)
{
	if (ba.isEmpty())
		return;
	QBuffer buf_in(&ba);
	QDataStream ds(&buf_in);
	buf_in.open(QIODevice::ReadOnly);
	unsigned char property_index;
	do { //unpack all updated properties
		ds >> property_index; //property index
		Q_ASSERT_X(property_index >= 0 && property_index < _properties.size(), "PropertyBag::from_updated_data", "out of range property index");
		_properties[property_index]->read_from_stream(ds);
		_touch(property_index);
	} while (!ds.atEnd());
}

//PropertyBase

PropertyBase::PropertyBase() : 
_bag(0), 
_index(0xFF)
{
}

PropertyBase::~PropertyBase()
{
	Q_ASSERT_X(_bag, "PropertyBase::~PropertyBase", "property was not added in a bag");
}

void PropertyBase::reset()
{
	_bag->_reset(_index);
}

void PropertyBase::touch()
{
	_bag->_touch(_index);
}

bool PropertyBase::updated() const
{
	return _bag->_updated(_index);
}
