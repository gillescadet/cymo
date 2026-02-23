//Gilles Cadet (August 2009)

#ifndef CYMO_CAMERA_LOGIC_FLY_H
#define CYMO_CAMERA_LOGIC_FLY_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_camera_logic.h"
#include "cymo_flight.h"

namespace CYMO
{

	struct WorldCursor;

	//CameraLogicFly
	class CameraLogicFly : public CameraLogic
	{
		
		Q_OBJECT

	public:
		CameraLogicFly(const QString &name);
		virtual ~CameraLogicFly();

	public:
		void set_flight(Flight *flight);

	public: //overriden from CameraLogic
		void _attach();
		void _detach();
		void _update(Ogre::Camera &camera, const WorldCursor &cursor, float elpasedTime, float alpha);
	
	private:
		Ogre::Vector3 _position_speed_vector;
		Flight *_flight;
		int _flight_point_index;
		float _flight_min_distance;
	};

}

#endif //CYMO_CAMERA_LOGIC_FLY_H