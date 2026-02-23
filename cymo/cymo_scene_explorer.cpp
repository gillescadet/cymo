//!Gilles Cadet (August 2009)

#include "cymo_scene_explorer.h"
#include "cymo_ogre_scene_manager_model.h"

#include "OgreSceneManager.h"

using namespace CYMO;

SceneExplorer::SceneExplorer(Ogre::SceneManager *scene_manager, QWidget *parent) : QDialog(parent)
{
	setupUi(this);
	_scene_manager = scene_manager;
	_scene_manager_model = NULL;
}


SceneExplorer::~SceneExplorer()
{
	delete _scene_manager_model;
}

void SceneExplorer::on_mRefreshButton_clicked()
{
	attach();
}

void SceneExplorer::detach()
{	
	if (_scene_manager_model) {
		delete _scene_manager_model;
		mTreeView->setModel(NULL);
		_scene_manager_model = NULL;
	}
}

void SceneExplorer::attach()
{
	if (_scene_manager_model) detach();
	_scene_manager_model = new OgreSceneManagerModel(_scene_manager);
	mTreeView->setModel(_scene_manager_model);
}