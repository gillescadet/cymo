//Gilles Cadet (November 2009)

#include "cymo_service.h"

using namespace CYMO;

//ServiceInterface

ServiceInterface::ServiceInterface()
{
}

ServiceInterface::~ServiceInterface()
{
}

//Service

Service::Service(const QString &name) : _name(name) 
{
}

Service::~Service() 
{
}