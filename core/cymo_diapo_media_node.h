//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_MEDIA_NODE_H
#define CYMO_DIAPO_MEDIA_NODE_H

#include "cymo_core.h"

#include "cymo_diapo_sequence_node.h"

#include <QString>

namespace CYMO
{

	//DiapoMediaNode
	class CYMO_CORE_API DiapoMediaNode : public DiapoSequenceNode
	{
	public:
		const QString &ressource() { return _ressource; }
		bool has_audio() const { return _has_audio; }
		bool has_image() const { return _has_image; }

	private:
		DiapoMediaNode(const QString &ressource, int duration, bool has_audio, bool has_image);
		~DiapoMediaNode();

	private:
		const QString _ressource;
		bool _has_audio;
		bool _has_image;
		bool _loaded;

		friend class Diapo;
		friend class DiapoManager;
		friend class DiapoSequence;
	};

}

#endif //CYMO_DIAPO_MEDIA_NODE_H