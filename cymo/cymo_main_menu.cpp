//!Gilles Cadet (July 2009)

#include "cymo_main_menu.h"

using namespace CYMO;

MainMenu::MainMenu(QWidget *parent) : QDialog(parent)
{
	setupUi(this);
}

void MainMenu::on_mQuitButton_clicked(void)
{
	qApp->quit();
	reject();
}

void MainMenu::on_mResumeButton_clicked(void)
{
	reject();
}

void MainMenu::on_mSettingsButton_clicked(void)
{
	emit show_widget("GraphicsSettings");
	reject();
}

void MainMenu::on_mViewFpsButton_clicked(void)
{
	emit show_widget("RenderStats");
	reject();
}

void MainMenu::on_mSceneSwitcherButton_clicked(void)
{
	emit show_widget("SceneSelector");
	reject();
}

void MainMenu::on_mShowSceneButton_clicked(void)
{
	emit show_widget("SceneExplorer");
	reject();
}
