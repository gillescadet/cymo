//Gilles Cadet (November 2009)

#ifndef CYMO_REPLICA_H
#define CYMO_REPLICA_H

#include "cymo_core.h"

#include "cymo_property.h"

#include <QString>

namespace CYMO
{
	
	//Replica
	class CYMO_CORE_API Replica : public PropertyBag
	{
	public:
		Replica(const QString &name, bool master, bool slave);
		virtual ~Replica();

	public:
		bool is_master() const { return _master; }
		bool is_slave() const { return _slave; }
		const QString &name() { return _name; }

	public:
		//virtual void update(float elapsed_time) = 0;
		virtual void synchronize(int timestamp) = 0;

	private:
		const QString _name;
		const bool _master;
		const bool _slave;
	};

}

#endif //CYMO_REPLICA_H