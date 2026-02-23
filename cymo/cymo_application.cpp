//Gilles Cadet (August 2009)

//PUT OGRE HEADERS AT TOP CAUSE A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreConfigOptionMap.h"
#include "OgreLogManager.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
//OGRE_END

#include "cymo_application.h"
#include "cymo_game_widget.h"
#include "cymo_interface.h"
#include "cymo_world.h"

using namespace CYMO;



//Application
Application::Application(int& argc, char** argv) : QApplication(argc, argv)
{
	//first thing to do
	_ogre_root = new Ogre::Root("plugins.ini", "settings.ini", "cymo.log");
	_msg_handler = qInstallMsgHandler(qtMessageHandler);
}

Application::~Application()
{
	//last thing to do
	qInstallMsgHandler(_msg_handler);
	OGRE_DELETE _ogre_root;
}

void Application::log(const char *msg_str, QtMsgType msg_type)
{
	qtMessageHandler(msg_type, msg_str);
}

void Application::log(const QString &msg_str, QtMsgType msg_type)
{
	qtMessageHandler(msg_type, msg_str.toAscii());
}

void Application::log(const std::string &msg_str, QtMsgType msg_type)
{
	qtMessageHandler(msg_type, msg_str.c_str());
}

bool Application::_init_render_options(Ogre::NameValuePairList &render_options)
{
	if (!_ogre_root->restoreConfig() && !_ogre_root->showConfigDialog()) return false;
	Ogre::RenderSystem *render_system = _ogre_root->getRenderSystem();
	Ogre::ConfigOptionMap &options = render_system->getConfigOptions();
	std::map<Ogre::String, Ogre::ConfigOption>::iterator it;
	for (it = options.begin(); it != options.end(); it++)	{
		Ogre::ConfigOption &option = (*it).second;
		render_options[option.name] = option.currentValue;
	}
	return render_options.size() > 0;
}

int Application::run()
{	
	//Render options initialisation
	Ogre::NameValuePairList render_options;
	if (!_init_render_options(render_options)) return 1;
	//Root initialisation	
	_ogre_root->initialise(0);
	//Interface initialisation	
	GameWidget widget;
	Interface interface;
	interface.initialise(&widget, render_options);
	//QT infinite event loop
	return exec();
}