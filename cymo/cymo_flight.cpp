//Gilles Cadet (May 2010)

#include "cymo_flight.h"

using namespace CYMO;

//Flight

Flight::Flight(const QString &name) :
_name(name)
{
}

Flight::~Flight()
{
}

void Flight::add_point(const Ogre::Vector3 &position, const Ogre::Quaternion &orientation)
{
	_points.append(FlightPoint(position, orientation));
}

int Flight::get_point_count() const
{
	return _points.size();
}

const Ogre::Vector3 &Flight::get_position(int index) const
{
	return _points.at(index).position;
}

const Ogre::Quaternion &Flight::get_orientation(int index) const
{
	return _points.at(index).orientation;
}