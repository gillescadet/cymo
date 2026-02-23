//Gilles Cadet (August 2009)

#ifndef CYMO_ARCHIVE_SELECTOR
#define CYMO_ARCHIVE_SELECTOR

#include "cymo_precompiler.h"

#include <QWidget>

class QDirModel;
class Ui_ArchiveSelector;

namespace CYMO
{	

	//SceneSwitcher
	class ArchiveSelector : public QWidget
	{
		Q_OBJECT

	public:
		ArchiveSelector(const QString &scene_directory = "./");
		virtual ~ArchiveSelector();

	public slots:
		void on_mRefresh_clicked();
		void on_mSwitch_clicked();		

	public:
		void refresh();

	private:
		QDirModel *mDir_model;
		QString mPath;
		Ui_ArchiveSelector *_ui;

	};
}

#endif //CYMO_ARCHIVE_SELECTOR