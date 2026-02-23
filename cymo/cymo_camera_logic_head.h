//Gilles Cadet (March 2010)

#ifndef CYMO_CAMERA_LOGIC_HEAD_H
#define CYMO_CAMERA_LOGIC_HEAD_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreVector3.h"
//OGRE_END

#include "cymo_precompiler.h"

#include "cymo_camera_logic.h"

namespace CYMO
{

	class Actor;
	struct WorldCursor;

	//CameraLogicHead
	class CameraLogicHead : public CameraLogic
	{
		
		Q_OBJECT

	public:
		CameraLogicHead(const QString &name);
		virtual ~CameraLogicHead();

	public: //overriden from CameraLogic
		void _attach();
		void _detach();
		void _update(Ogre::Camera &camera, const WorldCursor &cursor, float elpasedTime, float alpha);

	private:
		void _update_direction(Ogre::Camera &camera, Actor *actor, float elapsed_time, float alpha, bool is_moving, bool is_walking, Ogre::Vector3 rot_vector);

	private:
		bool _direct_synchronisation;
	
	};

}

#endif //CYMO_CAMERA_LOGIC_HEAD_H