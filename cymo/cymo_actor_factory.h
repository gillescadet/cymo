//Gilles Cadet (March 2010)

#ifndef CYMO_ACTOR_FACTORY_H
#define CYMO_ACTOR_FACTORY_H

#include "cymo_precompiler.h"

#include <QPair>
#include <QString>
#include <QVector>

namespace CYMO
{

	class Actor;
	class ActorMotion;
	class ActorService;
	class KeyValueList;

	//ActorFactory
	class ActorFactory
	{
	public:
		ActorFactory();
		virtual ~ActorFactory();

	public:
		Actor *create_actor(const QString &name, bool master, const QString &model);
		Actor *create_actor(const QString &name, bool master, const QStringList &mesh_names, const KeyValueList &material_names, float elevation, float scale_factor);
		ActorMotion *create_motion(Actor *actor, const QString &name, ActorMotion *parent = NULL);
		void destroy_actor(Actor *actor);
		void destroy_motion(ActorMotion *animation);
		void get_weights(QVector<QPair<QString, float> > &weights);

	private:
		QVector<ActorMotion *> _motions;
	};

}

#endif //CYMO_ACTOR_FACTORY_H
