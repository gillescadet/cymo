//Gilles Cadet (August 2009)

#ifndef CYMO_SCENE_EXPLORER
#define CYMO_SCENE_EXPLORER

#include "cymo_precompiler.h"

//Gilles Cadet (August 2009)
//TODO: convert UI inheritance to UI encapsulation
#include "ui_cymo_scene_explorer.h"

namespace Ogre
{
	class SceneManager;
}

namespace CYMO
{

	class OgreSceneManagerModel;

	//SceneExplorer
	class SceneExplorer : public QDialog, private Ui::SceneExplorer
	{
		Q_OBJECT

	public:
		SceneExplorer(Ogre::SceneManager *scene_manager, QWidget *parent = 0);
		virtual ~SceneExplorer();

	public slots:
		void attach();
		void detach();
		void on_mRefreshButton_clicked();

	private:
		Ogre::SceneManager *_scene_manager;
		OgreSceneManagerModel *_scene_manager_model;

	};
}

#endif //CYMO_SCENE_EXPLORER