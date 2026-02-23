//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_SEQUENCE_H
#define CYMO_DIAPO_SEQUENCE_H

#include "cymo_core.h"

#include <QString>
#include <QVector>

namespace CYMO
{

	class DiapoMediaNode;
	class DiapoMediaRessource;
	class DiapoProgram;
	class DiapoSequenceNode;
	class DiapoTransitionNode;

	//DiapoSequence
	class CYMO_CORE_API DiapoSequence
	{
	public:
		bool add_program(DiapoProgram *program);
		DiapoMediaNode *add_media_node(const QString &ressource, int duration, bool has_audio, bool has_image, DiapoMediaRessource *media_ressource);
		DiapoTransitionNode *add_transition_node(int duration);
		DiapoSequenceNode *get_node(int index);
		int get_node_count();
		const QString &name() const { return _name; }

	private:
		DiapoSequence(const QString &name);
		virtual ~DiapoSequence();

	private:
		const QString _name;
		QVector<DiapoSequenceNode *> _nodes;

		friend class Diapo;
	};

}

#endif //CYMO_DIAPO_SEQUENCE_H