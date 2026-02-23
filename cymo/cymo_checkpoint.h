//Gilles Cadet (May 2010)

#ifndef CYMO_CHECKPOINT_H
#define CYMO_CHECKPOINT_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreVector3.h>
//OGRE_END

#include "cymo_precompiler.h"

#include <QString>

namespace CYMO
{

	//Checkpoint
	class Checkpoint
	{
	public:
		const QString &name() const { return _name; }
		Ogre::Vector3 get_random_point(Ogre::Vector3 mask_vector = Ogre::Vector3::UNIT_SCALE) const;
		const Ogre::Vector3 position() const { return _position; }
		const float radius() const { return _radius; }
		const QString &scene() const { return _scene; }
		const QString &zone() const { return _zone; }

	private:
		Checkpoint(const QString &name, const QString &scene, const QString &zone, Ogre::Vector3 position, float radius);
		virtual ~Checkpoint();

	private:
		const QString _name;
		const QString _scene;
		const QString _zone;
		const Ogre::Vector3 _position;
		const float _radius;

		friend class GroundService;
	};

}

#endif //CYMO_CHECKPOINT_H