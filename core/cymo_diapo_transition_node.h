//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_TRANSITION_H
#define CYMO_DIAPO_TRANSITION_H

#include "cymo_core.h"

#include "cymo_diapo_sequence_node.h"

namespace CYMO
{

	//DiapoTransitionNode
	class CYMO_CORE_API DiapoTransitionNode : public DiapoSequenceNode
	{
	private:
		DiapoTransitionNode(int duration);
		virtual ~DiapoTransitionNode();

		friend class DiapoSequence;
	};

}

#endif //CYMO_DIAPO_TRANSITION_H