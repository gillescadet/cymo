//Gilles Cadet (January 2010)

#include "cymo_diapo_common_player_factory.h"

#include "cymo_archive.h"
#include "cymo_archive_manager.h"
#include "cymo_diapo_clip_player.h"
#include "cymo_diapo_image_player.h"
#include "cymo_diapo_manager.h"

#define CYMO_DIAPO_COMMON_PLAYER_FACTORY_CLIP_BUFFER_DURATION		2000

#if 0

#define CYMO_DIAPO_COMMON_PLAYER_FACTORY_IMAGE_DEFAULT_DURATION		2000

#endif

using namespace CYMO;

//DiapoCommonPlayerFactory

DiapoCommonPlayerFactory::DiapoCommonPlayerFactory()
{
}

DiapoCommonPlayerFactory::~DiapoCommonPlayerFactory()
{
}

DiapoMediaPlayer *DiapoCommonPlayerFactory::create_media_player(Archive *archive, int &duration, bool &has_audio, bool &has_image)
{
	if (archive->type() == "Clip") {
		const int archive_duration = ArchiveManager::instance()->date_to_ms(archive->properties().value("duration", 0));
		if (archive_duration > 0) { 
			if (duration) //archive duration is used to clamp the clip duration
				//fixme: if the slide duration is volontary greater. What to do?
				; //duration = __min(duration, archive_duration);
			else
				duration = archive_duration;
		}
		if (!has_audio)
			has_image = true;
		return new DiapoClipPayer(CYMO_DIAPO_COMMON_PLAYER_FACTORY_CLIP_BUFFER_DURATION * 0.001f, archive, has_audio, has_image);
	}
	if (archive->type() == "Image") {
#if 0
		if (duration < 0)
			duration = CYMO_DIAPO_COMMON_PLAYER_FACTORY_IMAGE_DEFAULT_DURATION;
#endif
		has_audio = false;
		has_image = true;
		return new DiapoImagePlayer(archive);
	}
	return false;
}