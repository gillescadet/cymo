#ifndef TEST_THREADED_OGRE_H
#define TEST_THREADED_OGRE_H

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreFrameListener.h"
#include "OgreRenderWindow.h"
#include "OgreRoot.h"
//OGRE_END

#include <QtGui/QMainWindow>
#include "ui_test_threaded_ogre.h"

#include <QMutex>
#include <QMutexLocker>
#include <QTime>

class test_threaded_ogre : public QMainWindow, Ogre::FrameListener
{
	Q_OBJECT

public:
	test_threaded_ogre(QWidget *parent = 0, Qt::WFlags flags = 0);
	~test_threaded_ogre();

public slots:		
	void on_createOgreButton_clicked();

public:
	void external_log(const QString &log_message);

protected:
	bool frameStarted(const Ogre::FrameEvent& evt);
	bool frameRenderingQueued(const Ogre::FrameEvent& evt);
	bool frameEnded(const Ogre::FrameEvent& evt);

protected:
	void timerEvent(QTimerEvent *event);

signals:
	void external_log_added(const QString &log_message);

private slots:
	void _log(const QString &text);

private:
	Ui::test_threaded_ogreClass ui;
	
	int _frame_count;
	QTime _time;
	int _last_time;
	volatile int _fps;
};

#endif // TEST_THREADED_OGRE_H
