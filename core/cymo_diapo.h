//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_H
#define CYMO_DIAPO_H

#include "cymo_core.h"

#include <QHash>
#include <QList>
#include <QString>
#include <QStringList>
#include <QVector>

//#define CYMO_DIAPO_MAX_DATE	(24 * 60 * 60 * 1000)
#define CYMO_DIAPO_MAX_DATE	(1 * 60 * 60 * 1000) //limit to 1 hour

namespace CYMO
{

	class DiapoProgram;
	class DiapoScenario;
	class DiapoSequence;
	class DiapoSlide;
	
	//Diapo
	class CYMO_CORE_API Diapo
	{
	public:		
		DiapoScenario *add_scenario(bool is_continue);
		DiapoSequence *add_sequence(const QString &name);		
		bool compile();
		DiapoProgram *create_program(const QString &sequence_name, int start_date, int end_date, int interval, int count);		
		DiapoSlide *get_first_slide();
		DiapoSlide *get_next_slide(DiapoSlide *slide);
		DiapoScenario *get_scenario(int index);
		int get_scenario_count() const;
		const QString &get_title() const { return _title; }
		bool has_audio() const { return _has_audio; }
		bool has_image() const { return _has_image; }
		bool is_compiled() const { return _compiled; }
		bool load_from_file(const QString &file_name);
		bool make_slides(int max_date = CYMO_DIAPO_MAX_DATE);
		int max_date() const { return _max_date; }
		const QString &name() const { return _name; }						
		bool slide_made() const { return _slide_made; }

	private:
		Diapo(const QString &name, const QString &title, bool has_audio, bool has_image);
		virtual ~Diapo();

	private:
		const QString _name;
		const QString _title;
		QHash<QString, DiapoSequence *> _sequences;
		QVector<DiapoProgram *> _programs;
		bool _compiled;		
		bool _has_audio;
		bool _has_image;		
		QVector<DiapoScenario *> _scenarios;
		DiapoSlide * _first_slide;
		int _slide_index;
		bool _slide_made;
		int _max_date;

		friend class DiapoManager;
	};

}

#endif //CYMO_DIAPO_H
