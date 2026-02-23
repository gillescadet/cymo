//Gilles Cadet (August 2009)

#include "stream_selector.h"
#include "ui_stream_selector.h"

#include "cymo_file_stream.h"
#include "cymo_net_handle.h"
#include "cymo_net_handle_factory.h"
#include "cymo_net_client_data_stream.h"

#include <QFileDialog>
#include <QVariant>

StreamSelector::StreamSelector() :
ui(new Ui_StreamSelector),
_audio(false)
{
	ui->setupUi(this);
	ui->fileRadio->setChecked(true);
	on_fileRadio_clicked(true);
}

StreamSelector::~StreamSelector()
{
	delete ui;
}

void StreamSelector::refresh()
{
	if (ui->fileEdit->text().isEmpty())
		ui->fileEdit->setText(QCoreApplication::instance()->applicationDirPath() + "/media/videos/");
	ui->handleList->clear();
	CYMO::NetClientHandleFactory *f = CYMO::NetClientHandleFactory::instance();
	for (CYMO::NetHandle *nh = f->get_first_handle(); nh; nh = f->get_next_handle()) {
		CYMO::NetClientDataStream *data_stream = reinterpret_cast<CYMO::NetClientDataStream *>(nh->object());
		if (data_stream) {
			QListWidgetItem *item = new QListWidgetItem(data_stream->name());
			item->setData(Qt::UserRole, qVariantFromValue(reinterpret_cast<void *>(data_stream)));
			ui->handleList->addItem(item);
		}
	}
}

void StreamSelector::on_fileRadio_clicked(bool checked)
{
	ui->fileEdit->setEnabled(true);
	ui->fileButton->setEnabled(true);
	ui->handleList->setEnabled(false);
}

void StreamSelector::on_fileButton_clicked(bool checked)
{
	if (!ui->fileRadio->isChecked())
		 return;
	ui->fileEdit->setText(QFileDialog::getOpenFileName(this, tr("Open Video"), ".//media//videos", tr("Video Files (*.*)")));
}

void StreamSelector::on_handleRadio_clicked(bool checked)
{
	ui->fileEdit->setEnabled(false);
	ui->fileButton->setEnabled(false);
	ui->handleList->setEnabled(true);
}

void StreamSelector::on_chooseButton_clicked(bool checked)
{
	if (ui->fileRadio->isChecked()) {
		if (!ui->fileEdit->text().isEmpty()) {
			CYMO::FileStream *stream = new CYMO::FileStream(ui->fileEdit->text());
			emit _stream_selected(stream, _audio);
		}
	}
	else {
		QList<QListWidgetItem *> items = ui->handleList->selectedItems();
		if (items.count()) {
			QVariant data = items[0]->data(Qt::UserRole);
			CYMO::NetClientDataStream *data_sream = reinterpret_cast<CYMO::NetClientDataStream *>(data.value<void *>());
			emit _stream_selected(data_sream, _audio);
		}
	}
	hide();
}

void StreamSelector::on_refreshButton_clicked(bool checked)
{
	refresh();
}

void StreamSelector::select(bool audio)
{
	_audio = audio;
	if (_audio)
		setWindowTitle("Select Audio Stream");
	else
		setWindowTitle("Select Video Stream");
	refresh();
	show();
}