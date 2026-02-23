//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_SLIDE_H
#define CYMO_DIAPO_SLIDE_H

#include "cymo_core.h"

namespace CYMO
{

	class DiapoSequenceNode;

	//DiapoSlide
	class CYMO_CORE_API DiapoSlide
	{
	public:
		DiapoSequenceNode *node() { return _node; }
		int date() const { return _date; }
		int duration3() const { return _duration; }

	private:
		DiapoSlide(DiapoSequenceNode *node, int date, int duration);
		virtual ~DiapoSlide();

	private:
		DiapoSequenceNode *_node;
		DiapoSlide *_next;
		int _date;
		int _duration;

		friend class Diapo;
		friend class DiapoProgram;
	};

}

#endif //CYMO_DIAPO_SLIDE_H