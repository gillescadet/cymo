//Gilles Cadet (November 2009)

#ifndef CYMO_COMPONENT_H
#define CYMO_COMPONENT_H

#include "cymo_precompiler.h"

#include "cymo_key_value_list.h"

namespace CYMO
{

	class NetGameEvent;

	//Component
	class Component
	{
	public:
		const QString &name() const { return _name; }		

	public:		
		virtual bool initialise(const KeyValueList &params = KeyValueList()) = 0;		
		virtual void on_net_event(NetGameEvent *game_event) = 0;
		virtual void update(float elapsed_time) = 0;
		virtual void start() = 0;
		virtual bool is_started() const = 0;
		virtual void stop() = 0;		

	protected:
		Component(const QString &name) : _name(name) {}
		virtual ~Component() {}		

	private:
		const QString _name;

		friend class ComponentManager;
	};
}

#endif //CYMO_COMPONENT_H