//Gilles Cadet (December 2009)

#include "cymo_diapo_media_node.h"

using namespace CYMO;

//DiapoMediaNode

DiapoMediaNode::DiapoMediaNode(const QString &ressource, int duration, bool has_audio, bool has_image) : DiapoSequenceNode(DSNT_MEDIA, duration), 
_ressource(ressource),
_has_audio(has_audio), 
_has_image(has_image),
_loaded(false)
{
}

DiapoMediaNode::~DiapoMediaNode()
{
}