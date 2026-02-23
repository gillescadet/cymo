//Gilles Cadet (September 2009)

#include "data_transfer.h"
#include "ui_data_transfer.h"
#include "cymo_net_client_data_transfer.h"

#include <QFileInfo>
#include <QString>

DataTransfer::DataTransfer(CYMO::NetClientDataTransfer *data_transfer) : QWidget(),
_data_transfer(data_transfer),
_ui(new Ui_DataTransfer)
{
	_ui->setupUi(this);
	_ui->label->setText(_data_transfer->get_name());
	startTimer(100);
	_update_count = 0;
}

DataTransfer::~DataTransfer()
{
	delete _ui;
}

void DataTransfer::on_getButton_clicked(bool clicked)
{
	_data_transfer->get();
}

void DataTransfer::on_pauseButton_clicked(bool clicked)
{
	_data_transfer->pause();
}

void DataTransfer::on_saveButton_clicked(bool clicked)
{
	QFileInfo file_info(_data_transfer->get_name());
	_data_transfer->save_stats(file_info.baseName() + ".log");
}

void DataTransfer::timerEvent(QTimerEvent *event)
{
	_ui->progressBar->setMaximum(_data_transfer->byte_received() + _data_transfer->byte_remaining());
	_ui->progressBar->setValue(_data_transfer->byte_received());
	if (_data_transfer->byte_received() != _data_transfer->byte_remaining())
		if ((_update_count++ % 10) == 0)
			_ui->textEdit->append("Download @ " + qNum((_data_transfer->byte_received() * 8 / 1024.0f) / (_data_transfer->elapsed_time() * 0.001f)) + " kb/s");
}