//Gilles Cadet (November 2009)

#ifndef CYMO_COMPONENT_MANAGER_H
#define CYMO_COMPONENT_MANAGER_H

#include "cymo_precompiler.h"

#include "cymo_singleton.h"

#include <QVector>

namespace CYMO
{
	class Component;

	//ComponentManager
	class ComponentManager : public Singleton<ComponentManager>
	{
	public:
		ComponentManager();
		virtual ~ComponentManager();

	public:
		Component *create_component(const QString &name);
		void destroy_component(Component *component);

	private:
		QVector<Component *> _components;
	};

}

#endif //CYMO_COMPONENT_MANAGER_H