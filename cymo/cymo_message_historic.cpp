//Gilles Cadet (April 2010)

#include "cymo_message_historic.h"

using namespace CYMO;

//MessageHistoric

MessageHistoric::MessageHistoric()
{
}
MessageHistoric::~MessageHistoric()
{
	for (int i = 0; i < _items.size(); i++)
		delete _items[i];
}

void MessageHistoric::add_message(const QString &message, WorldMessageType message_type)
{
	_items.append(new MessageItem(message, message_type));
}

const MessageItem *MessageHistoric::get_message(int index) const
{
	if (index >= 0 && index < _items.size())
		return _items[index];
	return NULL;
}

int MessageHistoric::get_message_count() const
{
	return _items.size();
}