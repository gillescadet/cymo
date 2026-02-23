//Gilles Cadet (January 2010)

#include "cymo_diapo_web_player_factory.h"

#include "cymo_archive.h"
#include "cymo_diapo_web_player.h"

#if 0

#define CYMO_DIAPO_WEB_PLAYER_FACTORY_DEFAULT_DURATION		2000

#endif

using namespace CYMO;

//DiapoWebPlayerFactory

DiapoMediaPlayer *DiapoWebPlayerFactory::create_media_player(Archive *archive, int &duration, bool &has_audio, bool &has_image)
{
	if (archive->type() == "Text" || archive->type() == "Web") {
#if 0
		if (duration < 0)
			duration = CYMO_DIAPO_WEB_PLAYER_FACTORY_DEFAULT_DURATION;
#endif
		has_image = true;
		int width = 800;
		int height = 600;
		if (archive->get_item_count()) {
			const ArchiveItem *item = archive->get_item(0);
			const int margin = item->properties().value("margin", 0).toInt();
			width = item->properties().value("width", 0).toInt() + 2 * margin;
			height = item->properties().value("height", 0).toInt() + 2 * margin;			
			if (width <= 0 && height <= 0) {
				width = 800;
				height = 600;
			}
			else if (width <= 0)
				width = height * 4 / 3;
			else if (height <= 0)
				height = width * 3 / 4;		
		}
		return new DiapoWebPlayer(archive, QSize(width, height));
	}
	return NULL;
}