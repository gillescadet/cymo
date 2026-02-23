//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_CHANNEL_H
#define CYMO_DIAPO_CHANNEL_H

#include "cymo_core.h"

#include <QLinkedList>
#include <QString>
#include <QVector>

#define CYMO_DIAPO_CHANNEL_MAX_DATE	(24 * 60 * 60 * 1000)

namespace CYMO
{

	class DiapoProgram;
	class DiapoScenario;
	class DiapoSlide;

	//DiapoChannel
	class CYMO_CORE_API DiapoChannel
	{
	public:
		
	private:

	private:
		const QString _name;
		bool _has_audio;
		bool _has_image;		
		QVector<DiapoScenario *> _scenarios;
		QLinkedList<DiapoSlide *> _slides;
		int _slide_index;
		bool _slide_made;
		QLinkedList<DiapoSlide *>::iterator _slide_it;

		friend class Diapo;
	};

}

#endif //CYMO_DIAPO_CHANNEL_H