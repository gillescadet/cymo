//Gilles Cadet (March 2010)

#ifndef CYMO_ACTOR_SERVICE_INTERFACE_H
#define CYMO_ACTOR_SERVICE_INTERFACE_H

#include "cymo_precompiler.h"

#include "cymo_service.h"

#include <QPoint>
#include <QString>
#include <QStringList>

namespace Ogre
{
	class Entity;
	class Vector3;
}

namespace CYMO
{

	class Actor;
	class ActorMotion;
	class KeyValueList;

	//ActorServiceInterface
	class ActorServiceInterface : public ServiceInterface
	{
	public:		
		virtual Actor *create_actor(QString name, bool master, QString model = "bob") = 0;
		virtual Actor *create_actor(QString name, bool master, const QStringList mesh_names, const KeyValueList material_names, float elevation = 0.0f, float scale_factor = 1.0f) = 0;
		virtual ActorMotion *create_motion(Actor *actor, QString name, ActorMotion *parent = NULL) = 0;
		virtual void destroy_actor(QString name) = 0;
		virtual void destroy_motion(ActorMotion *animation) = 0;
		virtual Actor *get_actor(QString name) = 0;
		virtual int get_actor_count() = 0;
		virtual Actor *get_main_actor() = 0;
		virtual void set_ghost_mode(bool ghost_mode) = 0;
	};

}

#endif //CYMO_ACTOR_SERVICE_INTERFACE_H
