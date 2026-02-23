#include "test_phonon.h"

#include <QFileDialog>

#include <phonon/backendcapabilities.h>

test_phonon::test_phonon(QWidget *parent, Qt::WFlags flags)
	: QMainWindow(parent, flags)
{
	ui.setupUi(this);
	connect(ui.actionOpen, SIGNAL(triggered()), this, SLOT(_on_open_file()));
	QStringList mimes = Phonon::BackendCapabilities::availableMimeTypes();
	for (int i = 0; i < mimes.size(); i++)
		qDebug(mimes[i].toAscii());
}

test_phonon::~test_phonon()
{

}

void test_phonon::_on_open_file()
{
	QString fileName = QFileDialog::getOpenFileName(this, tr("Open Video"), "d://media//video", tr("Video Files (*.*)"));
	ui.videoPlayer->load(Phonon::MediaSource(fileName));
	ui.videoPlayer->play();
}
