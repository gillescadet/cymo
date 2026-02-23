//Gilles Cadet (October 2009)

#include <QtCore/QCoreApplication>

#include <QMutex>
#include <QStringList>

#include "cymo_archive.h"
#include "cymo_archive_manager.h"
#include "cymo_file_stream.h"
#include "cymo_media_clip.h"
#include "cymo_media_manager.h"
#include "cymo_ogg_clip.h"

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
	printf("%s\n", log_message.toAscii().data());
}

static void make_file(const QString &file_name, bool audio)
{
	log("Checking " + file_name + " ...");
	FileStream *stream = new CYMO::FileStream(file_name);
	MediaClip *media_clip = MediaManager::instance()->create_media_clip("OGG", audio, !audio);
	if (media_clip) {		
		log("Clip initialising...");
		QString seek_file_name(file_name + ".seek_table");
		OggClip *ogg_glip = reinterpret_cast<OggClip *>(media_clip);
		media_clip->initialise(stream, 2.0f);
		const bool seek_table_loaded = ogg_glip->load_seek_table(seek_file_name);
		if (seek_table_loaded) 
			log("Seek table loaded...");		
		if (!seek_table_loaded) {
			log("Building seek table...");
			while (media_clip->status() == MCS_INITIALISING)
				qApp->processEvents();		
			ogg_glip->build_seek_table();		
			while (media_clip->status() == MCS_SEEKING)
				qApp->processEvents();
			ogg_glip->save_seek_table(seek_file_name);
			log("Seek table built...");
		}
		MediaManager::instance()->destroy_media_clip(media_clip);
	}
	log("");
	delete stream;
}

static int run(const QString &filename)
{
	ArchiveManager *archive_manager = ArchiveManager::instance();
	if (archive_manager->load_from_file(filename)) {
		for (Archive *archive = archive_manager->get_first_archive(); archive; archive = archive_manager->get_next_archive()) {
			for (int i = 0; i < archive->get_item_count(); i++) {
				ArchiveItem *item = archive->get_item(i);
				if (item->mime() == "Ogg Vorbis")
					make_file(qApp->applicationDirPath() + item->url(), true);
				else if (item->mime() == "Ogg Theora")
					make_file(qApp->applicationDirPath() + item->url(), false);
			}
		}
	}
	else
		log("Unable to load archive " + filename);
	return 0;
}

int main(int argc, char *argv[])
{
	QCoreApplication a(argc, argv);
	QString filename;// = qApp->applicationDirPath() + "/media/archives/cymo.archive";
	QStringList args = a.arguments();
	if (args.size() == 2)
		filename = args.at(1);
	else {
		char str[256];
		fflush(stdin);
		printf("Archive filename: ");
		scanf("%s", str);
		filename = QString::fromAscii(str);
	}
	if (filename.isEmpty()) {
		log("make_seek_table ARCHIVE_FILENAME\n");
		return 1;
	}
	return run(filename);
}
