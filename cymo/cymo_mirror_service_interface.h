//Gilles Cadet (February 2010)

#ifndef CYMO_MIRROR_SERVICE_INTERFACE_H
#define CYMO_MIRROR_SERVICE_INTERFACE_H

#include "cymo_precompiler.h"

#include "cymo_service.h"

#include <QSize>

namespace CYMO
{

	class Mirror;

	//MirrorServiceInterface
	class MirrorServiceInterface : public ServiceInterface
	{
	public:
		virtual Mirror *create_mirror(QString name, QSize texture_size) = 0;
		virtual void destroy_mirror(QString name) = 0;
		virtual Mirror *get_mirror_by_index(int index) = 0;
		virtual Mirror *get_mirror_by_name(QString name) = 0;
		virtual int get_mirror_count() = 0;		
	};

}

#endif //CYMO_MIRROR_SERVICE_INTERFACE_H
