//Gilles Cadet (November 2009)

#include "cymo_replica.h"

using namespace CYMO;

Replica::Replica(const QString &name, bool master, bool slave) : 
_name(name),
_master(master),
_slave(slave)
{
	Q_ASSERT_X(master || slave, "Replica::Replica", "replica must be a master or a slave or both");
}

Replica::~Replica()
{
}
