//!Gilles Cadet (July 2009)

#include "cymo_archive_selector.h"

#include "cymo_world.h"
#include "ui_cymo_archive_selector.h"

#include <QDir>
#include <QDirModel>

using namespace CYMO;

ArchiveSelector::ArchiveSelector(const QString &scene_directory) :
_ui(new Ui_ArchiveSelector)
{
	_ui->setupUi(this);
	QStringList filters;
	filters.append("*.archive");
	filters.append("*.archive.xml");
	mDir_model = new QDirModel(filters, QDir::Files, QDir::Name);
	_ui->mSceneListView->setModel(mDir_model);	
	mPath = QApplication::applicationDirPath() + "/" + scene_directory;	
	refresh();
}

ArchiveSelector::~ArchiveSelector()
{
}

void ArchiveSelector::on_mRefresh_clicked()
{
	refresh();
}

void ArchiveSelector::on_mSwitch_clicked()
{
	QModelIndex id = _ui->mSceneListView->currentIndex();
	if (id.isValid()) {
		World::instance()->load_world(mDir_model->filePath(id));
		hide();
	}
}

void ArchiveSelector::refresh()
{	
	mDir_model->refresh();
	_ui->mSceneListView->setRootIndex(mDir_model->index(mPath));
	_ui->mSceneListView->setColumnWidth(0, 200);
}