//Gilles Cadet (November 2009)

#ifndef CYMO_CHAT_SERVICE_H
#define CYMO_CHAT_SERVICE_H

#include "cymo_core.h"

#include "cymo_event.h"
#include "cymo_key_value_list.h"
#include "cymo_chat_service_interface.h"
#include "cymo_service.h"

#include <QStringList>

namespace CYMO
{

	class ChatServiceWrapper;
	class Event;
	class NetClientMessenger;

	//ChatService
	class CYMO_CORE_API ChatService : public Service, public ChatServiceInterface
	{
	public:	//overriden from Service
		QStringList accepted_events();
		void event(Event *game_event);
		void get_statistics(KeyValueList &stats);
		bool initialise(const KeyValueList &params = KeyValueList());		
		bool is_started() const;		
		ChatServiceInterface *service_interface();
		void start();
		void stop();		
		void update(float elapsed_time);				

	private:
		ChatService(const QString &name);
		virtual ~ChatService();

	private: //overriden from ChatServiceInterface
		bool write_to(QString message, NetGroupID group_id);

	private:
		void _clear();

	private:
		ChatServiceWrapper *_wrapper;
		EventType _event_chat_type;
		bool _initialised;
		bool _started;
		int _message_count;
		NetClientMessenger *_net_messenger;

		friend class ServiceManager;
		friend class ChatServiceInterfaceObject;
	};
}

#endif //CYMO_CHAT_SERVICE_H