//Gilles Cadet (April 2010)

#ifndef CYMO_MESSAGE_HISTORIC_H
#define CYMO_MESSAGE_HISTORIC_H

#include "cymo_precompiler.h"

#include "cymo_world_interface.h"

#include <QVector>

namespace CYMO
{
	
	//MessageItem
	class MessageItem
	{
	public:
		MessageItem(QString a_message, WorldMessageType a_message_type) : message(a_message), message_type(a_message_type) {}

	public:
		QString message;
		WorldMessageType message_type;
	};

	//MessageHistoricController
	class MessageHistoricController
	{
	public:
		virtual void set_historic_index(int index) = 0;
	};

	//MessageHistoric
	class MessageHistoric
	{
	public:
		MessageHistoric();
		virtual ~MessageHistoric();

	public:
		void add_message(const QString &message, WorldMessageType message_type);
		const MessageItem *get_message(int index) const;
		int get_message_count() const;

	private:
		QVector<MessageItem *> _items;
	};

}

#endif //CYMO_MESSAGE_HISTORIC_H
	