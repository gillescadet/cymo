//Gilles Cadet (November 2009)

#include "cymo_core.h"
#include "cymo_key_value_list.h"
#include "cymo_licence_manager.h"
#include "cymo_net_group_id.h"
#include "cymo_version.h"
#include "cymo_system.h"

#include <QCoreApplication>
#include <QMetaType>
#include <QtDebug>
#include <QDate>
#include <QSettings>

namespace CYMO
{

	class Main
	{
	public:
		Main();
		~Main();
	};

}

using namespace CYMO;

static Main main;

//Main
Main::Main()
{
	printf(CYMO_TITLE"\n");
	printf("QT %s\n", QT_VERSION_STR);
	System::create();
	qRegisterMetaType<KeyValueList>("KeyValueList");
	qRegisterMetaType<NetGroupID>("NetGroupID");
}

Main::~Main()
{
	printf("BYE\n");
}