//Gilles Cadet (December 2009)

#include "cymo_diapo_program.h"

#include "cymo_diapo_media_node.h"
#include "cymo_diapo_sequence.h"
#include "cymo_diapo_slide.h"
#include "cymo_diapo_transition_node.h"

#include <limits.h>

#include <QtDebug>

using namespace CYMO;

//DiapoProgram

DiapoProgram::DiapoProgram(const QString &sequence_name, int start_date, int end_date, int interval, int count) : DiapoSequenceNode(DSNT_PROGRAM, -1), 
_sequence_name(sequence_name),
_start_date(start_date),
_end_date(end_date),
_interval(interval),
_count(count),
_sequence(NULL),
_added(false)
{
}

DiapoProgram::~DiapoProgram()
{
}

bool DiapoProgram::compile(QSet<DiapoSequence *> &visited_sequences, bool has_audio, bool has_image)
{
	if (visited_sequences.contains(_sequence)) {
		qWarning() << "[Diapo::compile] cycle detected with sequence " + _sequence->name();
		return false;
	}
	visited_sequences.insert(_sequence);	
	for (int i = 0; i < _sequence->get_node_count(); i++) {
		DiapoSequenceNode *node = _sequence->get_node(i);
		switch (node->type()) {
			case DSNT_MEDIA:
				{
					DiapoMediaNode *media_node = static_cast<DiapoMediaNode *>(node);
					//check audio/image compatibility
					if (media_node->has_audio() && !has_audio) {
						qWarning() << "[Diapo::compile] media node " +  media_node->ressource() + " do not support audio for sequence " + _sequence->name();
						return false;
					}
					if (media_node->has_image() && !has_image) {
						qWarning() << "[Diapo::compile] media node " +  media_node->ressource() + " do not support image for sequence " + _sequence->name();
						return false;
					}	
				}
				break;
			case DSNT_PROGRAM:
				{
					DiapoProgram *sub_program = static_cast<DiapoProgram *>(node);
					if (!sub_program->compile(visited_sequences, has_audio, has_image))
						return false;
				}
				break;
		}
	}
	return true;
}

int DiapoProgram::add_slides(int parent_date, int current_date, int max_date, QVector<DiapoSlide *> &program_slides)
{
	const int start_date = _start_date == -1 ? current_date : parent_date + _start_date;	
	const int end_date = _end_date == -1 ? max_date : __min(max_date, parent_date + _end_date);
	int play_date = start_date;
	int loop_count = _count == 0 ? INT_MAX : _count;	
	while (play_date < end_date && loop_count) { //repeat until end_date reached or all loop are done
		for (int i = 0; i < _sequence->get_node_count(); i++) { //execute the whole sequence
			DiapoSequenceNode *node = _sequence->get_node(i);
			int node_duration = 0;
			switch (node->type()) 
			{
			case DSNT_MEDIA: 
			case DSNT_TRANSITION:
				{
					node_duration = node->duration2();
					if (node_duration <= 0)
						node_duration = end_date - play_date;
					if (play_date + node_duration > end_date) {
						loop_count = 0;
						break;
					}
					program_slides.append(new DiapoSlide(node, play_date, node_duration));						
				}
				break;
			case DSNT_PROGRAM:
				{
					node_duration = static_cast<DiapoProgram *>(node)->add_slides(start_date, play_date, end_date, program_slides);
					if (node_duration < 0) {
						qWarning() << "[DiapoProgram::add_slides] bad program duration";
						return -1;
					}
				}
				break;
			}						
			play_date += __max(_interval, node_duration);
		}
		loop_count--;
	}
	if (play_date - start_date >= 0)
		return play_date - current_date;
	return 0;
}