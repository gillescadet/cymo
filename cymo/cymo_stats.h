//Gilles Cadet (March 2010)

#ifndef CYMO_STATS_H
#define CYMO_STATS_H

#include "cymo_key_value_list.h"

#include <QIcon>
#include <QTime>
#include <QWidget>

class Ui_Stats;

namespace CYMO
{

	//Stats
	class Stats : public QWidget
	{

		Q_OBJECT

	public:
		Stats();
		virtual ~Stats();

	public slots:
		void attach();
		void detach();

	protected:	
		bool event(QEvent *event);

	private:
		void _set(const KeyValueList &stats);

	private:
		Ui_Stats *_ui;
	};

}

#endif //CYMO_MESSENGER_H