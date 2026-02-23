//Gilles Cadet (November 2009)

#ifndef CYMO_REPLICA_SERVICE_H
#define CYMO_REPLICA_SERVICE_H

#include "cymo_core.h"

#include "cymo_replica_service_interface.h"
#include "cymo_service.h"

#include <QPair>
#include <QStringList>
#include <QVector>

namespace CYMO
{

	class NetHandle;
	class ReplicaServiceWrapper;

	//ReplicaService
	class CYMO_CORE_API ReplicaService : public Service, public ReplicaServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *game_event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		ReplicaServiceInterface *service_interface();
		void start();
		void stop();		
		void update(float elapsed_time);				

	private:
		ReplicaService(const QString &name);
		virtual ~ReplicaService();

	private: //overriden from ReplicaServiceInterface
		bool add_replica(Replica *replica);
		void remove_all();
		void remove_replica(Replica *replica);

	private:
		void _clear();

	private:
		ReplicaServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		int _send_count;
		QVector<QPair<Replica *, NetHandle *> > _replicas;
		float _elapsed_time;

		friend class ServiceManager;
	};

}

#endif //CYMO_REPLICA_SERVICE_H