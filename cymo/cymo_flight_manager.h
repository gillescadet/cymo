//Gilles Cadet (May 2010)

#ifndef CYMO_FLIGHT_MANAGER_H
#define CYMO_FLIGHT_MANAGER_H

#include "cymo_precompiler.h"

#include "cymo_iterator.h"
#include "cymo_singleton.h"

#include <QHash>

namespace CYMO
{

	class Flight;

	//FlightManager
	class FlightManager : public Singleton<FlightManager>
	{
	public:
		class Iterator : public GenericIterator<QHash<QString, Flight *>::iterator> 
		{
			friend class FlightManager;
		};	

	public:				
		Flight *create_flight(const QString &name);
		Flight *get_flight_by_name(const QString &name);
		Iterator get_flight_iterator();
		Flight *get_next_flight(Iterator &iterator);
		int get_flight_count() const;
		bool load_from_file(QString file_name);
		bool save_to_file(QString file_name) const;

	private:
		FlightManager();
		virtual ~FlightManager();

	private:
		QHash<QString, Flight *> _flights;

		friend class Singleton<FlightManager>;
	};

}

#endif //CYMO_FLIGHT_MANAGER_H