//Gilles Cadet (November 2009)

#include "cymo_component_manager.h"

#include "cymo_voice_component.h"

using namespace CYMO;

//ComponentManager

template<>
SingletonBase *Singleton<ComponentManager>::_instance = NULL;

ComponentManager::ComponentManager()
{
}

ComponentManager::~ComponentManager()
{
	for (int i = 0; i < _components.size(); i++)
		delete _components[i];
}

Component *ComponentManager::create_component(const QString &name)
{
	if (name == "VOICE") {
		VoiceComponent *voice_component = new VoiceComponent(name);
		_components.append(voice_component);
		return voice_component;
	}
	return NULL;
}

void ComponentManager::destroy_component(Component *component)
{
	const int index = _components.indexOf(component);
	if (index >= 0) {
		_components.remove(index);
		delete component;
	}
}