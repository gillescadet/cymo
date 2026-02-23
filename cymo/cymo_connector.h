//Gilles Cadet (October 2009)

#ifndef CYMO_CONNECTOR_H
#define CYMO_CONNECTOR_H

#include "cymo_precompiler.h"

#include <QWidget>

class Ui_Connector;

namespace CYMO
{	

	class World;
	
	//Connector
	class Connector : public QWidget
	{	

		Q_OBJECT

	public:
		Connector();
		virtual ~Connector();

	public slots:
		void attach();
		void detach();
		void on_connectButton_clicked();

	protected:
		bool event(QEvent *event);
		void timerEvent(QTimerEvent *event);

	private:
		Ui_Connector *_ui;
		World *_world;
		bool _connected_to_master;
		bool _connected_to_streamer;
		int _timer_id;
		int _start_time;
	};

}

#endif //CYMO_CONNECTOR_H