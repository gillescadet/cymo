//Gilles Cadet (March 2010)

#ifndef CYMO_GROUND_H
#define CYMO_GROUND_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include <OgreVector3.h>
//OGRE_END

#include "cymo_precompiler.h"

#include <QString>

namespace CYMO
{

	//Ground
	class Ground
	{
	public:
		bool do_not_distroy() const { return _do_not_destroy; }
		const QString &name() const { return _name; }
		const QString &scene() const { return _scene; }

	public:
		virtual float get_height(Ogre::Vector3 point) = 0;
		virtual bool is_on_ground(Ogre::Vector3 point) = 0;		

	protected:
		Ground(const QString &name, const QString &scene, bool do_not_destroy) : _name(name), _scene(scene), _do_not_destroy(do_not_destroy) {}
		virtual ~Ground() {}

	private:
		const QString _name;
		const QString _scene;
		bool _do_not_destroy;

		friend class GroundService;
	};

}

#endif //CYMO_GROUND_H