//Gilles Cadet (November 2009)

#include "cymo_chat_service.h"

#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_net_class.h"
#include "cymo_net_class_factory.h"
#include "cymo_net_client_messenger.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_event_manager.h"

namespace CYMO
{

	//ChatServiceWrapper
	class ChatServiceWrapper : public ChatServiceInterface
	{
	public:
		ChatServiceWrapper(AsynchronousMethodQueue *queue, ChatService *service) : ami(queue, service) {}

	public:
		bool write_to(QString message, NetGroupID group_id)
		{
			return ami.invoke(&ChatServiceInterface::write_to, message, group_id);
		}		

	private:
		AsynchronousMethodInvoker<ChatServiceInterface> ami;
	};

}

using namespace CYMO;

//ChatService

ChatService::ChatService(const QString &name) : Service(name),
_initialised(false),
_message_count(0)
{
	_wrapper = new ChatServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

ChatService::~ChatService()
{
	_clear();
	delete _wrapper;
}

QStringList ChatService::accepted_events()
{
	return QStringList();
}

void ChatService::_clear()
{
}

void ChatService::event(Event *game_event)
{
}

void ChatService::get_statistics(KeyValueList &stats)
{
	stats.insert("message_count", qNum(_message_count));
}

bool ChatService::initialise(const KeyValueList &params)
{
	if (_initialised)
		return true;
	const QString &messenger_class = params.value("messenger_class", "NetMessenger");
	const QString &messenger_object = params.value("messenger_object", "messenger");
	_net_messenger = NULL;
	NetClass *c = NetClientClassFactory::instance()->get_class(messenger_class);
	if (c)
		_net_messenger = static_cast<NetClientMessenger *>(c->get_object(messenger_object));
	if (!_net_messenger) { //if not alreaady created, try to create
		NetHandle *nh = NetClientHandleFactory::instance()->create_handle("cymo://master/" +  messenger_object + "?class=" + messenger_class);
		if (!nh) {
			_clear();
			qWarning() << "[ChatService::initialise] unable to create messenger handle";
			return false;
		}
		_net_messenger = static_cast<NetClientMessenger *>(nh->object());
		if (!_net_messenger) {
			NetClientHandleFactory::instance()->destroy_handle(nh);		
			_clear();
			qWarning() << "[ChatService::initialise] unable to get messenger object";
			return false;
		}
	}
	_event_chat_type = EventManager::instance()->get_type("chat");
	_initialised = true;
	return true;
}

bool ChatService::is_started() const
{
	return _started;
}

ChatServiceInterface *ChatService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void ChatService::start()
{
	if (!_initialised)
		return;
	_started = true;
}

void ChatService::stop()
{
	if (!_initialised)
		return;
	_started = false;
}

void ChatService::update(float elapsed_time)
{
}

bool ChatService::write_to(QString message, NetGroupID group_id)
{
	if (!_started)
		return false;
	if (message.isEmpty()) {
		qWarning() << "[ChatService::write_to] empty text";
		return false;
	}
	if (_net_messenger->send_text(message, group_id)) {
		_message_count++;
		return true;
	}
	return false;
}