//Gilles Cadet (October 2009)

#include "cymo_licence_manager.h"
#include "cymo_system.h"
#include "cymo_version.h"

#include <QtCore/QCoreApplication>
#include <QMutex>
#include <QMutexLocker>
#include <QTime>

#include <stdio.h>

#define PWD "efmqijof48"

QMutex mutex;

using namespace CYMO;

static void qtMessageHandler(QtMsgType type, const char* msg)
{	
	QMutexLocker l(&mutex);
	switch (type)
	{
	case QtDebugMsg: 
		printf("[QtDebug]: %s\n", msg); 
		break;
	case QtWarningMsg: 
		printf("[QtWarning]: %s\n", msg); 
		break;
	case QtCriticalMsg: 
		printf("[QtCritical]: %s\n", msg); 
		break;
	case QtFatalMsg: 
		printf("[QtFatal]: %s\n", msg); 
		break;
	}
}

static void log(const QString log_message)
{
	QMutexLocker l(&mutex);
	printf("[GEN_KEY] %s\n", log_message.toAscii().data());
}

int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);	
	qInstallMsgHandler(qtMessageHandler);
	log("*** " + QString(CYMO_TITLE) + " ***");
	char pwd_ref[256], pwd[256], last_day[256], mode[256], owner[256];
	for (int i = 0; i < strlen(PWD); i++)
		pwd_ref[i] = PWD[i]-1;
	pwd_ref[strlen(PWD)] = 0;
	printf("\n");
	printf("Password: ");
	int c;
	int l = 0;
	while ((c = System::instance()->getch()) != 0xD) {
		pwd[l++] = c;
		printf("*");
	}
	pwd[l] = 0;
	printf("\n");
	if (strcmp(pwd, pwd_ref))
		return -1;	
	printf("Last day (YYYYMMDD): ");
	gets(last_day);
	printf("Mode: ");
	gets(mode);
	printf("Owner: ");
	gets(owner);
	QDate date = QDate::fromString(QString(last_day), "yyyyMMdd");
	QByteArray key = LicenceManager::instance()->encode_key(date, QString(mode).toInt(), QString(owner));
	printf("Key: %s\n", key.data());
	LicenceManager::instance()->decode_key(key);
	LicenceManager::instance()->print();
	return 0;	
}
