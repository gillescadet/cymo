//Gilles Cadet (October 2009)

#ifndef CYMO_NET_METHOD_H
#define CYMO_NET_METHOD_H

#include "cymo_core.h"

#include "cymo_net_priority.h"
#include "cymo_net_reliability.h"

namespace CYMO
{

	//NetMethod
	class CYMO_CORE_API NetMethod
	{
	public:
		int index() const { return _index; }

	public:
		NetPriority net_priotity() const { return _net_priotity; }
		NetReliability net_reliability() const { return _net_reliability; }
		bool use_timestamp() const { return _use_timestamp; }
		void update(int index) {
			_index = index;
		}
		void update(int index, NetPriority np, NetReliability nr, bool use_timestamp) {
			_index = index;
			_net_priotity = np;
			_net_reliability = nr;			
			_use_timestamp = use_timestamp;
		}

	protected:
		NetMethod(int index, NetPriority np, NetReliability nr, bool use_timestamp) : 
			 _index(index), _net_priotity(np), _net_reliability(nr), _use_timestamp(use_timestamp) {}
		virtual ~NetMethod() {}

	private:
		NetPriority _net_priotity;
		NetReliability _net_reliability;
		bool _use_timestamp;
		int _index;

		friend class NetClass;
	};

}

#endif //CYMO_NET_METHOD_H