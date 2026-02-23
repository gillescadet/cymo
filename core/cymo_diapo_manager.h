//Gilles Cadet (December 2009)

#ifndef CYMO_DIAPO_MANAGER_H
#define CYMO_DIAPO_MANAGER_H

#include "cymo_core.h"

#include "cymo_singleton.h"

#include <QHash>
#include <QVector>

class QDomElement;

namespace CYMO
{

	class Diapo;
	class DiapoMediaRessource;
	class DiapoProgram;
	class DiapoSequence;

	//DiapoManager
	class CYMO_CORE_API DiapoManager : public Singleton<DiapoManager>
	{
	public:
		Diapo *create_diapo(const QString &name, const QString &title, bool has_audio, bool has_image);		
		void destroy_diapo(Diapo *diapo);		
		Diapo *get_diapo(const QString &name);
		int get_diapo_count() const;
		Diapo *load_diapo(const QByteArray &content, DiapoMediaRessource *media_ressource);				
		Diapo *load_diapo(const QString &file_name, DiapoMediaRessource *media_ressource);				

	private:
		DiapoManager();
		virtual ~DiapoManager();

	private:		
		Diapo *_read_diapo(QDomElement *diapo_elem, DiapoMediaRessource *media_ressource);
		void _read_media(DiapoSequence *sequence, QDomElement *media_elem, DiapoMediaRessource *media_ressource);
		DiapoProgram *_read_program(Diapo *diapo, QDomElement *prog_elem);		
		void _read_scenario(Diapo *diapo, QDomElement *scenario_elem);
		void _read_sequence(Diapo *diapo, QDomElement *sequence_elem, DiapoMediaRessource *media_ressource);
		void _read_transition(DiapoSequence *sequence, QDomElement *transition_elem);

	private:
		QHash<QString, Diapo *> _diapos;

		friend class Singleton<DiapoManager>;
	};
}

#endif //CYMO_DIAPO_MANAGER_H