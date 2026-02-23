//Gilles Cadet (December 2009)

#ifndef CYMO_REPLICA_SERVICE_INTERFACE_OBJECT_H
#define CYMO_REPLICA_SERVICE_INTERFACE_OBJECT_H

#include "cymo_core.h"

#include "cymo_service.h"
#include "cymo_replica_service.h"

namespace CYMO
{

	class ReplicaServiceInterfaceObject : public ServiceInterfaceObject, public ReplicaServiceInterface
	{

		Q_OBJECT

	public:
		ReplicaServiceInterfaceObject(ReplicaService *service) : _service(service)
		{
			CYMO_SERVICE_CONNECT_METHOD(add_replica(Replica *replica));
			CYMO_SERVICE_CONNECT_METHOD(remove_all());
			CYMO_SERVICE_CONNECT_METHOD(remove_replica(Replica *replica));
		}

	public:
		bool add_replica(Replica *replica)
		{
			lock_return_value();
			emit _add_replica(replica);
			return get_return_value<bool>();
		}
		void remove_all()
		{
			emit remove_all();
		}
		void remove_replica(Replica *replica)
		{
			emit remove_replica(replica);
		}

	signals:
		bool _add_replica(Replica *replica);
		void _remove_all();
		void _remove_replica(Replica *replica);

	private:
		ReplicaService *_service;
	};
}

#endif //CYMO_REPLICA_SERVICE_INTERFACE_OBJECT_H