//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_MEDIA_RESSOURCE_H
#define CYMO_DIAPO_MEDIA_RESSOURCE_H

#include "cymo_core.h"

namespace CYMO
{

	class DiapoMedia;

	//DiapoMediaRessouce
	class CYMO_CORE_API DiapoMediaRessource
	{
	public:
		virtual bool add_media(const QString &ressource, int &duration, bool &has_audio, bool &has_image) = 0;		
	};

}

#endif //CYMO_DIAPO_MEDIA_RESSOURCE_H