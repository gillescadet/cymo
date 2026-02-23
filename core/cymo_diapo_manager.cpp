//Gilles Cadet (December 2009)

#include "cymo_diapo_manager.h"

#include "cymo_archive_manager.h"
#include "cymo_diapo.h"
#include "cymo_diapo_media_node.h"
#include "cymo_diapo_media_ressource.h"
#include "cymo_diapo_program.h"
#include "cymo_diapo_scenario.h"
#include "cymo_diapo_sequence.h"

#include <QDomDocument>
#include <QFile>
#include <QStringList>
#include <QtDebug>
#include <QXmlStreamWriter>

#define CYMO_DIAPO_MANAGER_VERSION "1.0"

using namespace CYMO;

//DiapoManager

template<>
DiapoManager *Singleton<DiapoManager>::_instance = NULL;

DiapoManager::DiapoManager()
{
}

DiapoManager::~DiapoManager()
{
	QList<Diapo *> all_diapos = _diapos.values();
	for (int i = 0; i < all_diapos.size(); i++)
		delete all_diapos[i];
}

Diapo *DiapoManager::create_diapo(const QString &name, const QString &title, bool has_audio, bool has_image)
{
	if (_diapos.contains(name)) {
		qWarning() << "[DiapoManager::create_diapo] diapo " + name + " is already added";
		return NULL;
	}
	if (!has_audio && !has_image) {
		qWarning() << "[DiapoManager::create_diapo] diapo none audio/image support";
		return false;
	}
	Diapo *diapo = new Diapo(name, title, has_audio, has_image);
	_diapos.insert(name, diapo);
	return diapo;
}

void DiapoManager::destroy_diapo(Diapo *diapo)
{
	if (_diapos.contains(diapo->name())) {
		_diapos.remove(diapo->name());
		delete diapo;
	}
}

Diapo *DiapoManager::get_diapo(const QString &name)
{
	return _diapos.value(name, NULL);
}

int DiapoManager::get_diapo_count() const
{
	return _diapos.size();
}

DiapoProgram *DiapoManager::_read_program(Diapo *diapo, QDomElement *prog_elem)
{
	QDomNamedNodeMap prog_att = prog_elem->attributes();
	QDomNode sequence_node = prog_att.namedItem("sequence");
	QDomNode start_node = prog_att.namedItem("start");
	QDomNode end_node = prog_att.namedItem("end");
	QDomNode interval_node = prog_att.namedItem("interval");
	QDomNode count_node = prog_att.namedItem("count");
	if (!sequence_node.isNull()) {
		int start_date = -1, end_date = -1, interval = 0, count = 1;
		if (!start_node.isNull())
			start_date = ArchiveManager::instance()->date_to_ms(start_node.toAttr().value());
		if (!end_node.isNull())
			end_date = ArchiveManager::instance()->date_to_ms(interval_node.toAttr().value());
		if (!interval_node.isNull())
			interval = ArchiveManager::instance()->date_to_ms(interval_node.toAttr().value());
		if (!count_node.isNull())
			count = count_node.toAttr().value().toInt();
		DiapoProgram *program = diapo->create_program(sequence_node.toAttr().value(), start_date, end_date, interval, count);
		if (program)
			return program;
	}
	qWarning() << "[DiapoManager::_read_program] bad progam";
	return NULL;
}

void DiapoManager::_read_scenario(Diapo *diapo, QDomElement *scenario_elem)
{
	QDomNamedNodeMap scenario_att = scenario_elem->attributes();
	QDomNode continue_node = scenario_att.namedItem("continue");
	DiapoScenario *scenario = diapo->add_scenario(continue_node.isNull() || continue_node.toAttr().value() != "no");
	if (scenario) {
		QDomNode prog_node = scenario_elem->firstChild();
		while (!prog_node.isNull()) {
			QDomElement prog_elem = prog_node.toElement();
			if (!prog_elem.isNull()) {
				if (prog_elem.tagName() == "program") { // diapo/scenario/program
					DiapoProgram *program = _read_program(diapo, &prog_elem);
					if (!scenario->add_program(program))
						qWarning() << "[DiapoManager::_read_scenario] unable to add program";
				}
				else
					qWarning() << "[DiapoManager::_read_scenario] unknown element " + prog_elem.tagName();
			}
			else
				qWarning() << "[DiapoManager::_read_scenario] null element";
			prog_node = prog_node.nextSibling();
		}
		return;
	}
	qWarning() << "[DiapoManager::_read_scenario] bad scenario";
}

void DiapoManager::_read_media(DiapoSequence *sequence, QDomElement *media_elem, DiapoMediaRessource *media_ressource)
{
	QDomNamedNodeMap media_att = media_elem->attributes();
	QDomNode ressource_node = media_att.namedItem("ressource");
	QDomNode duration_node = media_att.namedItem("duration");
	QDomNode audio_node = media_att.namedItem("audio");
	QDomNode image_node = media_att.namedItem("image");
	if (!ressource_node.isNull()) {
		int duration = -1;
		if (!duration_node.isNull())
			duration = ArchiveManager::instance()->date_to_ms(duration_node.toAttr().value());						
		if (sequence->add_media_node(ressource_node.toAttr().value(), duration, audio_node.toAttr().value() == "yes", image_node.toAttr().value() == "yes", media_ressource))
			return;
	}	
	qWarning() << "[DiapoManager::_read_media] bad media";
}

void DiapoManager::_read_transition(DiapoSequence *sequence, QDomElement *transition_elem)
{
	QDomNamedNodeMap transition_att = transition_elem->attributes();
	QDomNode duration_node = transition_att.namedItem("duration");
	if (!duration_node.isNull()) {
		const int duration = ArchiveManager::instance()->date_to_ms(duration_node.toAttr().value());						
		if (sequence->add_transition_node(duration))
			return;
	}
	qWarning() << "[DiapoManager::_read_transition] bad transition";
}

void DiapoManager::_read_sequence(Diapo *diapo, QDomElement *sequence_elem, DiapoMediaRessource *media_ressource)
{
	QDomNamedNodeMap sequence_att = sequence_elem->attributes();
	QDomNode name_node = sequence_att.namedItem("name");
	if (!name_node.isNull()) {
		DiapoSequence *sequence = diapo->add_sequence(name_node.toAttr().value());
		if (sequence) {
			QDomNode sequence_node = sequence_elem->firstChild();
			while (!sequence_node.isNull()) {
				QDomElement sub_sequence_elem = sequence_node.toElement();
				if (sub_sequence_elem.isNull())
					qWarning() << "[DiapoManager::_read_sequence] null element";
				else if (sub_sequence_elem.tagName() == "media") // diapo/sequence/media
					_read_media(sequence, &sub_sequence_elem, media_ressource);					
				else if (sub_sequence_elem.tagName() == "program") { // diapo/sequence/program
					DiapoProgram *program = _read_program(diapo, &sub_sequence_elem);
					if (!sequence->add_program(program))
						qWarning() << "[DiapoManager::_read_sequence] unable to add program";
				}
				else if (sub_sequence_elem.tagName() == "transition") // diapo/sequence/transition
					_read_transition(sequence, &sub_sequence_elem);					
				else
					qWarning() << "[DiapoManager::_read_sequence] unknown element " + sub_sequence_elem.tagName();
				sequence_node = sequence_node.nextSibling();
			}
			return;
		}
	}
	qWarning() << "[DiapoManager::_read_sequence] bad sequence";
}

Diapo *DiapoManager::_read_diapo(QDomElement *diapo_elem, DiapoMediaRessource *media_ressource)
{
	QDomNamedNodeMap diapo_att = diapo_elem->attributes();
	QDomNode name_node = diapo_att.namedItem("name");
	QDomNode version_node = diapo_att.namedItem("version");
	QDomNode title_node = diapo_att.namedItem("title");
	QDomNode audio_node = diapo_att.namedItem("audio");
	QDomNode image_node = diapo_att.namedItem("image");
	if (!name_node.isNull() && !version_node.isNull() && !title_node.isNull() && !audio_node.isNull() && !image_node.isNull()) {
		if (version_node.toAttr().value() == CYMO_DIAPO_MANAGER_VERSION) {
			Diapo *diapo = create_diapo(name_node.toAttr().value(), title_node.toAttr().value(), audio_node.toAttr().value() == "yes", image_node.toAttr().value() == "yes");
			if (diapo) {
				QDomNode diapo_node = diapo_elem->firstChild();
				while(!diapo_node.isNull()) {
					QDomElement sub_diapo_elem = diapo_node.toElement();
					if (sub_diapo_elem.isNull())
						qWarning() << "[DiapoManager::_fill_diapo] null element";
					else if (sub_diapo_elem.tagName() == "scenario") // diapo/scenario
						_read_scenario(diapo, &sub_diapo_elem);
					else if (sub_diapo_elem.tagName() == "sequence") // diapo/sequence
						_read_sequence(diapo, &sub_diapo_elem, media_ressource);
					else
						qWarning() << "[DiapoManager::_read_diapo] unkown element " + sub_diapo_elem.tagName();
					diapo_node = diapo_node.nextSibling();
				}
				return diapo;
			}
		}
	}
	qWarning() << "[DiapoManager::_read_diapo] bad diapo";
	return NULL;
}

Diapo *DiapoManager::load_diapo(const QByteArray &content, DiapoMediaRessource *media_ressource)
{
	QDomDocument doc("diapo");
	QString err_msg;
	int err_line, err_column;
	if (!doc.setContent(content, false, &err_msg, &err_line, &err_column)) {
		qWarning() << "[Diapo::load_diapo] XML Pare Error: " + err_msg + " @ line " + qNum(err_line) + ", column" + qNum(err_column);		
		return NULL;
	}
	QDomElement diapo_elem = doc.documentElement();
	if (diapo_elem.tagName() == "diapo") { // diapo
		Diapo *diapo = _read_diapo(&diapo_elem, media_ressource);
		if (diapo)
			return diapo;
	}
	qWarning() << "[Diapo::load_diapo] unable to load diapo";
	return NULL;
}

Diapo *DiapoManager::load_diapo(const QString &file_name, DiapoMediaRessource *media_ressource)
{	
	QFile file(file_name);
	if (!file.open(QIODevice::ReadOnly | QFile::Text)) {
		qWarning() << "[Diapo::load_diapo] unable to open file " + file_name;
		return NULL;
	}
	Diapo *diapo = load_diapo(file.readAll(), media_ressource);
	file.close();
	return diapo;
}