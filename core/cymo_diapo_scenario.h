//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_SCENARIO_H
#define CYMO_DIAPO_SCENARIO_H

#include "cymo_core.h"

#include <QVector>

namespace CYMO
{

	class DiapoProgram;
	class DiapoSlide;

	//DiapoScenario
	class CYMO_CORE_API DiapoScenario
	{
	public:		
		bool add_program(DiapoProgram *program);
		bool add_slides(int max_date, QVector<DiapoSlide *> &slides);
		bool is_continue() const { return _is_continue; }
		DiapoProgram *get_program(int index);
		int get_program_count() const;

	private:
		DiapoScenario(bool is_continue);
		virtual ~DiapoScenario();

	private:
		bool _is_continue;
		QVector<DiapoProgram *> _programs;

		friend class Diapo;
	};

}

#endif //CYMO_DIAPO_SCENARIO_H