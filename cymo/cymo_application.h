//Gilles Cadet (August 2009)

#ifndef CYMO_APPLICATION_H
#define CYMO_APPLICATION_H

#include <QApplication>

#include "OgreCommon.h"

namespace Ogre
{
	class Root;
}

namespace CYMO
{	
	
	//Application
	class Application : public QApplication
	{
		Q_OBJECT

	public:
		Application(int & argc, char ** argv);
		virtual ~Application();

	public:
		void log(const char *msg_str, QtMsgType msg_type = QtDebugMsg);
		void log(const QString &msg_str, QtMsgType msg_type = QtDebugMsg);
		void log(const std::string &msg_str, QtMsgType msg_type = QtDebugMsg);
		int run();

	private:
		bool _init_render_options(Ogre::NameValuePairList &render_options);

	private:
		Ogre::Root *_ogre_root;
		QtMsgHandler _msg_handler;
};

}

#endif //CYMO_APPLICATION_H
