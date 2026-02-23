//!Gilles Cadet (July 2009)

#ifndef CYMO_MAIN_MENU
#define CYMO_MAIN_MENU

#include "cymo_precompiler.h"

//Gilles Cadet (August 2009)
//TODO: convert UI inheritance to UI encapsulation
#include "ui_cymo_main_menu.h"

#include <QDialog>

namespace CYMO
{

	//MainMenu
	class MainMenu : public QDialog, private Ui::MainMenu
	{
		Q_OBJECT

	public:
		MainMenu(QWidget *parent = 0);

	public slots:
		void on_mQuitButton_clicked(void);
		void on_mResumeButton_clicked(void);
		void on_mSettingsButton_clicked(void);
		void on_mViewFpsButton_clicked(void);
		void on_mSceneSwitcherButton_clicked(void);
		void on_mShowSceneButton_clicked(void);

	signals:
		void show_widget(const QString &widget_name);

	};
}

#endif //CYMO_MAIN_MENU