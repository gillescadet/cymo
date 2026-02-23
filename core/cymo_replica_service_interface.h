//Gilles Cadet (December 2009)

#ifndef CYMO_REPLICA_SERVICE_INTERFACE_H
#define CYMO_REPLICA_SERVICE_INTERFACE_H

#include "cymo_core.h"

#include "cymo_service.h"

namespace CYMO
{

	class Replica;

	//ReplicaServiceInterface
	class CYMO_CORE_API ReplicaServiceInterface : public ServiceInterface
	{
	public:
		virtual bool add_replica(Replica *replica) = 0;
		virtual void remove_all() = 0;
		virtual void remove_replica(Replica *replica) = 0;
	};

}

#endif //CYMO_REPLICA_SERVICE_INTERFACE_H