//Gilles Cadet (May 2010)

#ifndef CYMO_FLIGHT_H
#define CYMO_FLIGHT_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreQuaternion.h"
#include "OgreVector3.h"
//OGRE_BEGIN

#include "cymo_precompiler.h"

#include <QString>
#include <QVector>

namespace CYMO
{

	//FlightPoint
	class FlightPoint
	{
	public:
		FlightPoint(const Ogre::Vector3 &a_position, const Ogre::Quaternion &a_orientation) : position(a_position), orientation(a_orientation) {}
		FlightPoint() {}

	public:
		FlightPoint &operator =(const FlightPoint &other) { position = other.position; orientation = other.orientation; return *this; }

	public:
		Ogre::Vector3 position;
		Ogre::Quaternion orientation;
	};


	//Flight
	class Flight
	{
	public:
		void add_point(const Ogre::Vector3 &position, const Ogre::Quaternion &orientation);
		int get_point_count() const;
		const Ogre::Vector3 &get_position(int index) const;
		const Ogre::Quaternion &get_orientation(int index) const;
		const QString &name() const { return _name; }

	private:
		Flight(const QString &name);
		virtual ~Flight();

	private:
		const QString _name;
		QVector<FlightPoint> _points;

		friend class FlightManager;
	};

}

#endif //CYMO_FLIGHT_H