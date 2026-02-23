//Gilles Cadet (December 2009)

#include "cymo_diapo_slide.h"

#include "cymo_diapo_sequence_node.h"

using namespace CYMO;

//DiapoSlide

DiapoSlide::DiapoSlide(DiapoSequenceNode *node, int date, int duration) :
_node(node),
_date(date),
_duration(duration)
{
}

DiapoSlide::~DiapoSlide()
{
}