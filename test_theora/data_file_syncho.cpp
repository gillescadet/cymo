//Gilles Cadet (September 2009)

#include "data_file_synchro.h"
#include "ui_data_transfer.h"
#include "cymo_net_client_file_synchro.h"

#include <QBitArray>
#include <QFileInfo>
#include <QString>

FileSynchroWidget::FileSynchroWidget(CYMO::NetClientFileSynchro *file_synchro) : QWidget(),
_file_synchro(file_synchro),
_ui(new Ui_DataTransfer),
_done(false)
{
	_ui->setupUi(this);
	_ui->label->setText(file_synchro->name());
}

FileSynchroWidget::~FileSynchroWidget()
{
	delete _ui;
}

void FileSynchroWidget::on_getButton_clicked(bool clicked)
{
	_time.start();
	_last_time = _time.elapsed();
	_last_byte_received = 0;
	_file_synchro->get();
	startTimer(10);
}

void FileSynchroWidget::timerEvent(QTimerEvent *event)
{
	int cur_time = _time.elapsed();
	int elapsed_time = cur_time - _last_time;
	if (elapsed_time >= 1000) {
		int byte_received = _file_synchro->byte_received() - _last_byte_received;
		_last_byte_received = _file_synchro->byte_received();
		_last_time = cur_time;
		if (byte_received)
			_ui->textEdit->append(qNum(_file_synchro->byte_received()) +
			"/" + qNum(_file_synchro->size()) + " bytes" + 
			" @ " + QString().number((byte_received * 8 / 1024.0f) / (elapsed_time * 0.001f), 'f', 1) + " kb/s" +
			" (~ " + QString().number((_file_synchro->byte_received() * 8 / 1024.0f) / (cur_time * 0.001f), 'f', 1) + " kb/s)");
#if 1
		_update_reception_image();
#endif
	}
	if (_done)
		return;
	_ui->progressBar->setMaximum(100);
	_ui->progressBar->setValue(_file_synchro->progression() * 100);
	if (_file_synchro->get() == CYMO::NCFSS_READY) {
		_ui->textEdit->append("File Ready: " + qNum(_time.elapsed()) + " ms");
		_done = true;
	}
	else if (_file_synchro->get() == CYMO::NCFSS_ERROR) {
		_ui->textEdit->append("File Error");
		_done = true;
	}
}

void FileSynchroWidget::_update_reception_image()
{
	QByteArray ba;
	ba = _file_synchro->bins();
	int bit_index = 0;
	int bit_count = ba.size();
	const int line_count = (ba.size() / 128 + 1) * 4;
	QImage image(512, line_count, QImage::Format_RGB32);
	image.fill(0x00000000);
	for (int y = 0; y < line_count; y += 4) {
		const int line_width = __min(128, bit_count) * 4;
		for (int x = 0; x < line_width; x += 4, bit_index++) {
			int color = 0x00777777;
			switch(ba[bit_index]) {
				case 1: color = 0x00FF0000; break;
				case 2: color = 0x0000FF00; break;
			}
			if (color) {
				for (int j = 0; j < 4; j++) {
					int *pixel = reinterpret_cast<int *>(image.scanLine(y + j) + 4 * x);
					for (int i = 0; i < 4; i++, pixel++)
						*pixel = color;
				}			
			}
		}
		bit_count -= 128; 
	}
	_ui->imageWidget->image = image;
	_ui->imageWidget->repaint();
}

