//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_SEQUENCE_NODE_H
#define CYMO_DIAPO_SEQUENCE_NODE_H

#include "cymo_core.h"

#include "cymo_diapo_sequence_node_type.h"

namespace CYMO
{

	//DiapoSequenceNode
	class CYMO_CORE_API DiapoSequenceNode
	{
	public:
		int duration2() const { return _duration2; }
		DiapoSequenceNodeType type() const { return _type; }

	protected:
		DiapoSequenceNode(DiapoSequenceNodeType type, int duration) : _type(type), _duration2(duration) {}
		virtual ~DiapoSequenceNode() {}

	private:
		const int _duration2;
		const DiapoSequenceNodeType _type;

		friend class DiapoSequence;
	};

}

#endif //CYMO_DIAPO_SEQUENCE_NODE_H