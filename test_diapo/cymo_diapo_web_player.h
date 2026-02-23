//Gilles Cadet (January 2010)

#ifndef CYMO_DIAPO_WEB_PLAYER_H
#define CYMO_DIAPO_WEB_PLAYER_H

#include "cymo_diapo_media_player.h"

#include <QByteArray>
#include <QWebPage>

namespace CYMO
{

	class AsynchronousStreamLoader;
	class DataStream;
	class NetStreamPack;

	//DiapoWebPlayer
	class DiapoWebPlayer : public QObject, public DiapoMediaPlayer
	{

		Q_OBJECT

	public:
		DiapoWebPlayer(Archive *archive);
		virtual ~DiapoWebPlayer();

	public: //overriden from DiapoMediaPlayer
		MediaFrame *get_next_frame();
		MediaSound16 *get_next_sound();
		void initialise();
		void mute(bool muted);
		void play();
		float position();
		void set_duration(float position) {}
		void set_position(float position);
		void stop();
		void update(float delta);

	public: //overriden from AdaptativeMediaLayer
		AdaptativeImageInterface *get_adaptative_image_interface();
		AdaptativeSoundInterface *get_adaptative_sound_interface();

	private slots:
		void _on_repaintRequested(const QRect &rect);

	private:
		bool _check_web_page();

	private:
		QWebPage *_web_page;
		QString _url;
		bool _repaint;
		NetStreamPack *_pack;
		AsynchronousStreamLoader *_stream_loader;
		bool _playing;
	};

}

#endif //CYMO_DIAPO_WEB_PLAYER_H