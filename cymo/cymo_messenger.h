//Gilles Cadet (November 2009)

#ifndef CYMO_MESSENGER_H
#define CYMO_MESSENGER_H

#include <QIcon>
#include <QTime>
#include <QWidget>

class Ui_Messenger;

namespace CYMO
{

	//Messenger
	class Messenger : public QWidget
	{

		Q_OBJECT

	public:
		Messenger();
		virtual ~Messenger();

	public slots:
		void attach();
		void detach();
		void on_chatButton_clicked();
		void on_talkButton_clicked(bool clicked);

	protected:	
		bool event(QEvent *event);
		void timerEvent(QTimerEvent *event);

	private:
		void _add_message(const QString &sender, const QString &message);
		void _add_receiver(const QString &name);
		QString _make_message(const QString &sender, const QString &message);
		void _show_error(const QString &error);

	private:
		Ui_Messenger *_ui;
		int _time_out;
		int _last_click_time;
		bool _sendind_message;
		QIcon _icon_chat_on;
		QIcon _icon_chat_off;
		QIcon _icon_talk_on;
		QIcon _icon_talk_off;
	};

}

#endif //CYMO_MESSENGER_H