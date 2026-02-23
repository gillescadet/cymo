//Gilles Cadet (September 2009)

#include "data_stream.h"
#include "ui_data_transfer.h"
#include "cymo_net_client_data_stream.h"

#include <QBitArray>
#include <QFileInfo>
#include <QString>

DataStreamWidget::DataStreamWidget(CYMO::NetClientDataStream *data_stream) : QWidget(),
_data_stream(data_stream),
_ui(new Ui_DataTransfer),
_paused(false)
{
	_ui->setupUi(this);
	_ui->label->setText(_data_stream->get_name());
	startTimer(10);
	_byte_target = 0;
	_paused = true;
	_last_time = 0;
	_last_byte_received = 0;
	_time.start();	
	//connect(_data_stream, SIGNAL(block_received(int, int)), this, SLOT(on_block_received(int, int)));
}

DataStreamWidget::~DataStreamWidget()
{
	delete _ui;
}

void DataStreamWidget::on_getButton_clicked(bool clicked)
{
	_data_stream->seek(0);
	_byte_target = 0;
	_paused = false;
	_data_stream->read(NULL, 1);
}

void DataStreamWidget::on_pauseButton_clicked(bool clicked)
{
	_paused = !_paused;
}

void DataStreamWidget::on_saveButton_clicked(bool clicked)
{
	QFileInfo file_info(_data_stream->get_name());
	QString file_name(file_info.baseName() + ".copy");
	_data_stream->save_to_file(file_name);
	_ui->textEdit->append("File saved: " + file_name);
}

void DataStreamWidget::_update_reception_image()
{
	QBitArray ba;
	_data_stream->bins(ba);
	int bit_index = 0;
	int bit_count = ba.size();
	const int line_count = (ba.size() / 256 + 1) * 4;
	QImage image(512, line_count, QImage::Format_RGB32);
	image.fill(0x00000000);
	for (int y = 0; y < line_count; y += 4) {
		const int line_width = __min(256, bit_count) / 2 * 4;
		for (int x = 0; x < line_width; x += 4, bit_index += 2) {
			int color = 0x00777777;
			switch(ba.testBit(bit_index) + 2 * ba.testBit(bit_index+1)) {
				case 1: color = 0x00FF0000; break;
				case 3: color = 0x0000FF00; break;
			}
			if (color) {
				for (int j = 0; j < 4; j++) {
					int *pixel = reinterpret_cast<int *>(image.scanLine(y + j) + 4 * x);
					for (int i = 0; i < 4; i++, pixel++)
						*pixel = color;
				}			
			}
		}
		bit_count -= 256; 
	}
	_ui->imageWidget->image = image;
	_ui->imageWidget->repaint();
}

void DataStreamWidget::timerEvent(QTimerEvent *event)
{
	_ui->progressBar->setMaximum(_data_stream->size());
	_ui->progressBar->setValue(_data_stream->byte_received());
	_ui->progressBar_2->setMaximum(_data_stream->size());
	_ui->progressBar_2->setValue(_data_stream->tell());
	//if (_data_stream->byte_received() != _data_stream->size()) 
	{
		int cur_time = _time.elapsed();
		int elapsed_time = cur_time - _last_time;
		if (elapsed_time >= 1000) {
			int byte_received = _data_stream->byte_received() - _last_byte_received;
			_last_byte_received = _data_stream->byte_received();
			_last_time = cur_time;
			if (byte_received)
				_ui->textEdit->append(qNum(_data_stream->byte_received()) +
				"/" + qNum(_data_stream->size()) + " bytes" + 
				" @ " + QString().number((byte_received * 8 / 1024.0f) / (elapsed_time * 0.001f), 'f', 1) + " kb/s" +
				" (~ " + QString().number((_data_stream->byte_received() * 8 / 1024.0f) / (cur_time * 0.001f), 'f', 1) + " kb/s)");
#if 1
			_update_reception_image();
#endif
		}
	}
	if (!_paused && _data_stream->tell() < _data_stream->byte_received()) {		
		int r = 0x7FF + (rand() & 0xFFF);
		//int r = 0x7FFFF + (rand() & 0xFFFFF);
		while (_data_stream->read(NULL, r))
			_byte_target += r;
	}
}

void DataStreamWidget::on_seekButton_clicked(bool clicked)
{
	_data_stream->seek(_ui->seekEdit->text().toInt());
	_data_stream->read(NULL, CYMO::NetClientDataStream::SLOT_SIZE);
}