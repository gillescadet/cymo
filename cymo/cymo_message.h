//Gilles Cadet (April 2010)

#ifndef CYMO_MESSAGE_H
#define CYMO_MESSAGE_H

#include "cymo_precompiler.h"

#include <QWidget>

class Ui_Message;

namespace CYMO
{
	
	class WidgetController;
	
	//Message
	class Message : public QWidget
	{

		Q_OBJECT

	public:
		Message();
		virtual ~Message();

	public slots:
		void attach();
		void detach();

	public:
		QObject *controller();

	protected:
		bool event(QEvent *event);

	private:
		Ui_Message *_ui;
		WidgetController *_widget_controller;
	};

}

#endif //CYMO_MESSENGER_3D_H