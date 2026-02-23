//Gilles Cadet (December 2009)

#ifndef CUMO_DIAPO_PROGRAM_H
#define CUMO_DIAPO_PROGRAM_H

#include "cymo_core.h"

#include "cymo_diapo_sequence_node.h"

#include <QString>
#include <QVector>

namespace CYMO
{

	class DiapoLoop;
	class DiapoSequence;
	class DiapoSlide;

	//DiapoProgram
	class CYMO_CORE_API DiapoProgram : public DiapoSequenceNode
	{
	public:
		int add_slides(int parent_date, int current_date, int max_date, QVector<DiapoSlide *> &program_slides);
		bool compile(QSet<DiapoSequence *> &visited_sequences, bool has_audio, bool has_image);
		int count() const { return _count; }
		int end_date() const { return _end_date; }
		int interval() const { return _interval; }
		const DiapoSequence *sequence() const { return _sequence; }		
		int start_date() const { return _start_date; }

	private:
		DiapoProgram(const QString &sequence_name, int start_date, int end_date, int interval, int count);
		virtual ~DiapoProgram();

	private:
		const QString _sequence_name;
		int _start_date;
		int _end_date;
		int _interval;
		int _count;
		DiapoSequence *_sequence;
		bool _added;
		
		friend class Diapo;
		friend class DiapoScenario;
		friend class DiapoSequence;
	};

}

#endif //CUMO_DIAPO_PROGRAM_H