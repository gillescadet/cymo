//Gilles Cadet (December 2009)

#include "cymo_service_manager_world_plugin.h"

#include "cymo_actor_service.h"
#include "cymo_door_service.h"
#include "cymo_environment_service.h"
#include "cymo_ground_service.h"
#include "cymo_net_service.h"
#include "cymo_mirror_service.h"
#include "cymo_reactor_service.h"
#include "cymo_robot_service.h"
#include "cymo_screen_service.h"
#include "cymo_visibility_service.h"

using namespace CYMO;

//ServiceManagerWorldPlugin

template<>
ServiceManagerWorldPlugin *Singleton<ServiceManagerWorldPlugin>::_instance = NULL;

Service *ServiceManagerWorldPlugin::create_service(const QString &name)
{	
	if (name == "ACTOR")
		return new ActorService(name);
	if (name == "DOOR")
		return new DoorService(name);
	if (name == "ENVIRONMENT")
		return new EnvironmentService(name);
	if (name == "GROUND")
		return new GroundService(name);
	if (name == "NET")
		return new NetService(name);
	if (name == "MIRROR")
		return new MirrorService(name);
	if (name == "REACTOR")
		return new ReactorService(name);
	if (name == "ROBOT")
		return new RobotService(name);
	if (name == "SCREEN")
		return new ScreenService(name);
	if (name == "VISIBILITY")
		return new VisibilityService(name);
	return NULL;
}