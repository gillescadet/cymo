;//Gilles Cadet (February 2010)

#ifndef CYMO_MIRROR_SERVICE_H
#define CYMO_MIRROR_SERVICE_H

#include "cymo_precompiler.h"

#include "cymo_mirror_service_interface.h"
#include "cymo_service.h"

#include <QHash>
#include <QSize>
#include <QVector>

namespace CYMO
{

	class MirrorServiceWrapper;

	//MirrorService
	class MirrorService : public Service, public MirrorServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		void pre_update(float elapsed_time);
		MirrorServiceInterface *service_interface();
		void start();		
		void stop();		
		void update(float elapsed_time);

	private:
		MirrorService(const QString &name);
		virtual ~MirrorService();

	private: //overriden from NetMirrorInterface	
		Mirror *create_mirror(QString name, QSize texture_size);
		void destroy_mirror(QString name);
		Mirror *get_mirror_by_index(int index);
		Mirror *get_mirror_by_name(QString name);
		int get_mirror_count();		

	private:
		void _clear();

	private:		
		MirrorServiceWrapper *_wrapper;
		bool _initialised;
		bool _started;
		QHash<QString, Mirror *> _mirror_names;
		QVector<Mirror *> _mirrors;

		friend class ServiceManagerWorldPlugin;
	};

}

#endif //CYMO_MIRROR_SERVICE_H