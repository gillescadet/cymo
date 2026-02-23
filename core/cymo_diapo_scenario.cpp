//Gilles Cadet (December 2009)

#include "cymo_diapo_scenario.h"

#include "cymo_diapo_program.h"

#include <QtDebug>

using namespace CYMO;

//DiapoScenario

DiapoScenario::DiapoScenario(bool is_continue) :
_is_continue(is_continue)
{
}

DiapoScenario::~DiapoScenario()
{
}

bool DiapoScenario::add_program(DiapoProgram *program)
{
	if (program->_added) {
		qWarning() << "[DiapoScenario::add_program] program already added";
		return false;
	}
	_programs.append(program);
	program->_added = true;
	return true;
}

bool DiapoScenario::add_slides(int max_date, QVector<DiapoSlide *> &slides)
{
	int play_date = 0;
	for (int i = 0; i < _programs.size() && play_date < max_date; i++) {
		const int program_duration = _programs[i]->add_slides(0, play_date, max_date, slides);
		if (program_duration < 0) {
			qWarning() << "[DiapoScenario::add_slides] bad program " + qNum(i);
			return false;
		}
		play_date += program_duration;
	}
	return true;
}

DiapoProgram *DiapoScenario::get_program(int index)
{
	if (index >= 0 && index < _programs.size())
		return _programs[index];
	return NULL;
}

int DiapoScenario::get_program_count() const
{
	return _programs.size();
}