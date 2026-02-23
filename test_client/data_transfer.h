//Gilles Cadet (September 2009)

#ifndef DATA_TRANSFER_H
#define DATA_TRANSFER_H

#include <QWidget>

namespace CYMO 
{
	class NetClientDataTransfer;
}

class Ui_DataTransfer;

class DataTransfer : public QWidget
{

	Q_OBJECT

public:
	DataTransfer(CYMO::NetClientDataTransfer *data_transfer);
	virtual ~DataTransfer();

public slots:
	void on_getButton_clicked(bool clicked);
	void on_pauseButton_clicked(bool clicked);
	void on_saveButton_clicked(bool clicked);

protected:
	void timerEvent(QTimerEvent *event);

private:
	CYMO::NetClientDataTransfer *_data_transfer;
	Ui_DataTransfer *_ui;
	int _update_count;
};

#endif //DATA_TRANSFER_H