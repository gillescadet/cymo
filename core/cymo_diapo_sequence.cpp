//Gilles Cadet (December 2009)

#include "cymo_diapo_sequence.h"

#include "cymo_diapo_program.h"
#include "cymo_diapo_media_node.h"
#include "cymo_diapo_media_ressource.h"
#include "cymo_diapo_transition_node.h"

#include <QtDebug>

using namespace CYMO;

//DiapoSequence
DiapoSequence::DiapoSequence(const QString &name) :
_name(name)
{
}

DiapoSequence::~DiapoSequence()
{
	for (int i = 0; i < _nodes.size(); i++)
		if (_nodes[i]->type() != DSNT_PROGRAM)
			delete _nodes[i];
}

bool DiapoSequence::add_program(DiapoProgram *program)
{
	if (program->_added) {
		qWarning() << "[DiapoSequence::add_program] Program already added";
		return false;
	}
	_nodes.append(program);
	program->_added = true;
	return true;
}

DiapoMediaNode *DiapoSequence::add_media_node(const QString &ressource, int duration, bool has_audio, bool has_image, DiapoMediaRessource *media_ressource)
{	
	if (!media_ressource->add_media(ressource, duration, has_audio, has_image)) {
		qWarning() << "[DiapoSequence::add_media_node] media " + ressource + " is not supported";
		return NULL;
	}
#if 0 //supported now
	if (duration <= 0) {
		qWarning() << "[DiapoSequence::add_media_node] media " + ressource + " has no duration";
		return NULL;
	}
#endif
	if (!has_audio && !has_image) {
		qWarning() << "[DiapoSequence::add_media_node] media " + ressource + " has no audio/image support";
		return NULL;
	}
	DiapoMediaNode *media_node = new DiapoMediaNode(ressource, duration, has_audio, has_image);
	_nodes.append(media_node);
	return media_node;
}

DiapoTransitionNode *DiapoSequence::add_transition_node(int duration)
{
	DiapoTransitionNode *transtion_node = new DiapoTransitionNode(duration);
	_nodes.append(transtion_node);
	return transtion_node;
}

DiapoSequenceNode *DiapoSequence::get_node(int index)
{
	if (index >= 0 && index < _nodes.size())
		return _nodes[index];
	return NULL;
}

int DiapoSequence::get_node_count()
{
	return _nodes.size();
}