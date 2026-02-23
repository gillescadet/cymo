//Gilles Cadet (August 2009)

#ifndef CYMO_CAMERA_LOGIC_WALK_H
#define CYMO_CAMERA_LOGIC_WALK_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_camera_logic.h"

namespace CYMO
{

	struct WorldCursor;

	//CameraLogicWalk
	class CameraLogicWalk : public CameraLogic
	{
		
		Q_OBJECT

	public:
		CameraLogicWalk(const QString &name);
		virtual ~CameraLogicWalk();

	public: //overriden from CameraLogic
		void _attach();
		void _detach();
		void _update(Ogre::Camera &camera, const WorldCursor &cursor, float elpasedTime, float alpha);
	
	private:
		Ogre::Vector3 _position_speed_vector;		
	};

}

#endif //CYMO_CAMERA_LOGIC_WALK_H