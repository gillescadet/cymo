//Gilles Cadet (September 2009)

#ifndef DATA_FILE_SYNCHRO_H
#define DATA_FILE_SYNCHRO_H

#include <QTime>
#include <QWidget>

namespace CYMO 
{
	class NetClientFileSynchro;
}

class Ui_DataTransfer;

class FileSynchroWidget : public QWidget
{

	Q_OBJECT

public:
	FileSynchroWidget(CYMO::NetClientFileSynchro *data_stream);
	virtual ~FileSynchroWidget();

	public slots:
		void on_getButton_clicked(bool clicked);

protected:
	void timerEvent(QTimerEvent *event);

private:
	void _update_reception_image();

private:
	CYMO::NetClientFileSynchro *_file_synchro;
	bool _done;
	Ui_DataTransfer *_ui;
	QTime _time;
	int _last_time;
	int _last_byte_received;

};

#endif //DATA_FILE_SYNCHRO_H