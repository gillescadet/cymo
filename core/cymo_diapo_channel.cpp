//Gilles Cadet (December 2009)

#include "cymo_diapo_channel.h"

#include "cymo_diapo_loop.h"
#include "cymo_diapo_manager.h"
#include "cymo_diapo_program.h"
#include "cymo_diapo_scenario.h"
#include "cymo_diapo_slide.h"

#include <QtDebug>
#include <QStack>

using namespace CYMO;

//DiapoChannel

DiapoChannel::DiapoChannel(const QString &name, bool has_audio, bool has_image) : 
_name(name),

{
}

DiapoChannel::~DiapoChannel()
{
	
}

