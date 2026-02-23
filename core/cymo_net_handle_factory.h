//Gilles Cadet (September 2009)

#ifndef CYMO_NET_HANDLE_FACTORY_H
#define CYMO_NET_HANDLE_FACTORY_H

#include "cymo_core.h"
#include "cymo_key_value_list.h"
#include "cymo_singleton.h"
#include "cymo_net_handle_id.h"
#include "cymo_net_priority.h"

#include <QVector>
#include <QHash>

namespace CYMO
{

	class NetHandle;

	//NetHandleFactory
	class CYMO_CORE_API NetHandleFactory
	{
	public:
		NetHandleFactory();
		virtual ~NetHandleFactory();
	
	public:
		NetHandle *get_first_handle();
		NetHandle *get_handle(NetHandleID handle_id);
		NetHandle *get_next_handle();
		int get_handle_count() const;

	public:
		void get_stats(KeyValueList &stat_list);

	protected:
		int _get_next_channel();

	protected:
		QHash<int, NetHandle *> _handles;
		QHash<int, NetHandle *>::Iterator _it;

	private:
		int _next_channel;
	};

	//NetClientHandleFactory
	class CYMO_CORE_API NetClientHandleFactory : public Singleton<NetClientHandleFactory>, public NetHandleFactory
	{
	public:		
		NetHandle *create_handle(const QString &ressource_name);				
		void destroy_handle(NetHandle *handle);

	private:
		NetClientHandleFactory();
		virtual ~NetClientHandleFactory();

	private:
		int _next_index;

		friend class Singleton<NetClientHandleFactory>;
	};

	//NetServerHandleFactory
	class CYMO_CORE_API NetServerHandleFactory : public Singleton<NetServerHandleFactory>, public NetHandleFactory
	{
	public:		
		NetHandle *create_handle(NetHandleID handle_id, const QString &ressource_name);				
		void destroy_handle(NetHandle *handle);
		void remove_peer(int peer_id);

	private:
		NetServerHandleFactory();
		virtual ~NetServerHandleFactory();

		friend class Singleton<NetServerHandleFactory>;
	};

}

#endif //CYMO_NET_HANDLE_FACTORY_H