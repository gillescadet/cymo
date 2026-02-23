#ifndef CYMO_WORLD_SERVICE_INTERFACE_H
#define CYMO_WORLD_SERVICE_INTERFACE_H

#include "cymo_precompiler.h"

#include <QStringList>

namespace CYMO
{

	//WorldMessageType
	enum WorldMessageType
	{
		WMT_DEBUG,
		WMT_PLAYER
	};

	//WorldInterface
	class WorldInterface
	{
	public:
		virtual QString get_connection_type() = 0;
		virtual QString get_mode() = 0;		
		virtual QString get_state() = 0;
		virtual bool is_loaded() = 0;
		virtual void load_world(QString filename) = 0;
		virtual void show_message(QString message, WorldMessageType message_type) = 0;
		virtual void show_messages(QStringList messages, WorldMessageType message_type) = 0;
		virtual void unload_world() = 0;
	};

}

#endif //CYMO_WORLD_SERVICE_INTERFACE_H
