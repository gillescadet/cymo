//Gilles Cadet (April 2010)

#include "cymo_zone.h"

using namespace CYMO;

//Zone

Zone::Zone(const QString name) : 
_name(name),
_short_description(name),
_long_description(name),
_handler(NULL)
{
}

Zone::~Zone()
{
}

QString Zone::description()
{
	if (_handler)
		return _handler->get_description();
	return _short_description;
}

QString Zone::long_description()
{
	if (_handler)
		return _handler->get_long_description();
	return _long_description;
}

void Zone::_set_description(const QString &short_description, const QString &long_description)
{
	if (!short_description.isEmpty())
		_short_description = short_description;
	if (long_description.isEmpty())
		_long_description = _short_description;
	else
		_long_description = long_description;
}