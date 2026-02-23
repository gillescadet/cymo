//Gilles Cadet (December 2009)

#include "cymo_diapo.h"

#include "cymo_diapo_media_node.h"
#include "cymo_diapo_manager.h"
#include "cymo_diapo_program.h"
#include "cymo_diapo_scenario.h"
#include "cymo_diapo_sequence.h"
#include "cymo_diapo_slide.h"

#include <QLinkedList>
#include <QtDebug>
#include <QSet>

using namespace CYMO;

//Diapo

Diapo::Diapo(const QString &name, const QString &title, bool has_audio, bool has_image) :
_name(name),
_title(title),
_compiled(false),
_slide_made(false),
_has_audio(has_audio),
_has_image(has_image),
_first_slide(NULL),
_max_date(CYMO_DIAPO_MAX_DATE)
{
}

Diapo::~Diapo()
{		
	for (int i = 0; i < _scenarios.size(); i++)
		delete _scenarios[i];
	for (DiapoSlide *slide = _first_slide; slide; slide = slide->_next)
		delete slide;
	QList<DiapoSequence *> all_sequences = _sequences.values();
	for (int i = 0; i < all_sequences.size(); i++)
		delete all_sequences[i];
	for (int i = 0; i < _programs.size(); i++)
		delete _programs[i];
}

DiapoSequence *Diapo::add_sequence(const QString &name)
{
	if (_sequences.contains(name)) {
		qWarning() << "[Diapo::add_sequence] sequence " + name + " already exist";
		return NULL;
	}
	
	DiapoSequence *new_sequence = new DiapoSequence(name);
	_sequences.insert(name, new_sequence);
	_compiled = false;
	return new_sequence;
}

DiapoProgram *Diapo::create_program(const QString &sequence_name, int start_date, int end_date, int interval, int count)
{
	if (start_date >= 0 && end_date >= 0 && end_date < start_date) {
		qWarning() << "[DiapoProgram::add_date] date incoherence";
		return false;
	}
	if (start_date < -1 || end_date < -1 || interval < 0 || count < 0) {
		qWarning() << "[DiapoProgram::add_date] invalid parameters";
		return false;
	}
	DiapoProgram *new_program = new DiapoProgram(sequence_name, start_date, end_date, interval, count);
	_programs.append(new_program);
	_compiled = false;
	return new_program;
}

bool Diapo::compile()
{
	if (_compiled) 
		return true;	
	for (int i = 0; i < _programs.size(); i++) { //resolve sequence name
		if (!_programs[i]->sequence()) {
			DiapoSequence *sequence = _sequences.value(_programs[i]->_sequence_name, NULL);
			if (!sequence) {				
				qWarning() << "[Diapo::compile] sequence name " + _programs[i]->_sequence_name + " not resolved";
				return false;
			}
			_programs[i]->_sequence = sequence;
		}
	}	
	for (int i = 0; i < _scenarios.size(); i++) { //check cycles and check audio/image compatibility
		DiapoScenario *scenario = _scenarios[i];
		for (int p = 0; p < scenario->get_program_count(); p++) {
			DiapoProgram *program = scenario->get_program(p);
			QSet<DiapoSequence *> visited_sequences;
			if (!program->compile(visited_sequences, _has_audio, _has_image)) {
				qWarning() << "[Diapo::compile] unable to compile program";
				return false;
			}
		}
	}
	_compiled = true;
	return _compiled;
}

DiapoScenario *Diapo::add_scenario(bool is_continue)
{
	DiapoScenario *scenario = new DiapoScenario(is_continue);
	_scenarios.append(scenario);
	return scenario;
}

DiapoScenario *Diapo::get_scenario(int index)
{
	if (index >= 0 && index < _scenarios.size())
		return _scenarios[index];
	return NULL;
}

int Diapo::get_scenario_count() const
{
	return _scenarios.count();
}

DiapoSlide *Diapo::get_first_slide()
{
	if (!_slide_made && !make_slides())
		return NULL;	
	return _first_slide;
}

DiapoSlide *Diapo::get_next_slide(DiapoSlide *slide)
{
	Q_ASSERT_X(_slide_made, "Diapo::get_next_slide", "slides are not made");
	return slide ? slide->_next : NULL;
}

bool Diapo::make_slides(int max_date)
{		
	if (_slide_made)
		return true;
	QLinkedList<DiapoSlide *> slides;
	for (int i = 0; i < _scenarios.size(); i++) {
		QVector<DiapoSlide *> scenario_slides;
		DiapoScenario *scenario = _scenarios[i];
		if (!scenario->add_slides(max_date, scenario_slides)) {
			qWarning() << "[Diapo::_make_slides] unable to make slides for scenario " + qNum(i);
			return false;
		}
		if (slides.isEmpty()) {
			for (int j = 0; j < scenario_slides.size(); j++) //copy all primary slides
				slides.append(scenario_slides[j]);
		}
		else {
			//add slides in hole
			QLinkedList<DiapoSlide *>::iterator it = slides.begin();
			int hole_start_date = 0;
			int hole_end_date = (*it)->date();
			int date_offset = 0;
			int slide_index = 0;
			while (slide_index < scenario_slides.size()) {
				DiapoSlide *slide = scenario_slides[slide_index];
				if (slide->date() + date_offset < hole_start_date) { //skip early slides
					slide_index++;
					continue;
				}
				bool find_new_hole = true;
				if (slide->date() + slide->duration3() + date_offset <= hole_end_date) { //can insert this slide before next date
					slides.insert(it, new DiapoSlide(slide->node(), slide->date() + date_offset, slide->duration3())); //copy because a slide can be used many times
					find_new_hole = !scenario->is_continue() && slide_index + 1 == scenario_slides.size();
				}
				if (find_new_hole) { 						
					while (++it != slides.end() && (*it)->date() <= (*(it-1))->date() + (*(it-1))->duration3()); //find another hole between two slides				
					if (it == slides.end())
						break;	
					hole_start_date = (*(it-1))->date() + (*(it-1))->duration3();
					hole_end_date = (*it)->date();
					if (!scenario->is_continue()) {
						slide_index = 0;
						date_offset = hole_start_date;
					}
				}
				else
					slide_index++;
			}
			//add slides at the end
			hole_start_date = slides.last()->date() + slides.last()->duration3();
			date_offset = 0;
			if (!scenario->is_continue()) {
				slide_index = 0;
				date_offset = hole_start_date;
			}
			while (slide_index < scenario_slides.size()) {
				DiapoSlide *slide = scenario_slides[slide_index];
				if (slide->date() + slide->duration3() + date_offset > max_date)
					break;
				if (slide->date() + date_offset >= hole_start_date) //can insert this slide before next date
					slides.append(new DiapoSlide(slide->node(), slide->date() + date_offset, slide->duration3())); //copy because a slide can be used many times
				slide_index++;
			}
			//delete all temporary slides
			for (slide_index = 0; slide_index < scenario_slides.size(); slide_index++) 
				delete scenario_slides[slide_index];
		}
	}	
	_first_slide = slides.first();
	for (QLinkedList<DiapoSlide *>::iterator it = slides.begin(); it != slides.end(); ++it) //copy simpler linked list
		(*it)->_next = (it + 1 == slides.end()) ? NULL : *(it + 1);
	_max_date = max_date;
	_slide_made = true;
	return true;
}