//Gilles Cadet (April 2010)

#ifndef CYMO_MESSENGER_3D_H
#define CYMO_MESSENGER_3D_H

#include "cymo_precompiler.h"

#include <QWidget>

class Ui_Messenger3d;

namespace CYMO
{

	class WidgetController;

	//Messenger3d
	class Messenger3d : public QWidget
	{

		Q_OBJECT

	public:
		Messenger3d();
		virtual ~Messenger3d();

	public slots:
		void attach();
		void detach();
		void on_closeButton_clicked();
		void on_sendButton_clicked();

	public:
		QObject *controller();

	protected: //overriden from QWidget
		bool event(QEvent *event);

	private:
		bool _send();

	private:
		Ui_Messenger3d *_ui;
		WidgetController *_widget_controller;
	};

}

#endif //CYMO_MESSENGER_3D_H