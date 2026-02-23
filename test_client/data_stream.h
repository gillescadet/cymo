//Gilles Cadet (September 2009)

#ifndef DATA_STREAM_H
#define DATA_STREAM_H

#include <QTime>
#include <QWidget>

namespace CYMO 
{
	class NetClientDataStream;
}

class Ui_DataTransfer;

class DataStreamWidget : public QWidget
{

	Q_OBJECT

public:
	DataStreamWidget(CYMO::NetClientDataStream *data_stream);
	virtual ~DataStreamWidget();

public slots:
	void on_getButton_clicked(bool clicked);
	void on_pauseButton_clicked(bool clicked);
	void on_saveButton_clicked(bool clicked);
	void on_seekButton_clicked(bool clicked);

protected:
	void timerEvent(QTimerEvent *event);

private:
	void _update_reception_image();

private:
	CYMO::NetClientDataStream *_data_stream;
	Ui_DataTransfer *_ui;
	bool _paused;
	QTime _time;
	int _byte_target;
	int _last_time;
	int _last_byte_received;
};

#endif //DATA_STREAM_H