//Gilles Cadet (February 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreCamera.h"
//OGRE_END

#include "cymo_mirror_service.h"

#include "cymo_archive_manager.h"
#include "cymo_asynchronous_method.h"
#include "cymo_asynchronous_method_event_queue.h"
#include "cymo_mirror.h"
#include "cymo_world.h"

#include <QStringList>
#include <QtDebug>

namespace CYMO
{

	//MirrorServiceWrapper
	class MirrorServiceWrapper : public MirrorServiceInterface
	{
	public:
		MirrorServiceWrapper(AsynchronousMethodQueue *queue, MirrorService *service) : ami(queue, service) {}

	private: //overriden from NetMirrorInterface	
		Mirror *create_mirror(QString name, QSize texture_size)
		{
			return ami.invoke(&MirrorServiceInterface::create_mirror, name, texture_size);
		}
		
		void destroy_mirror(QString name)
		{
			ami.invoke(&MirrorServiceInterface::destroy_mirror, name);
		}

		Mirror *get_mirror_by_index(int index)
		{
			return ami.invoke(&MirrorServiceInterface::get_mirror_by_index, index);
		}
		
		Mirror *get_mirror_by_name(QString name)
		{
			return ami.invoke(&MirrorServiceInterface::get_mirror_by_name, name);
		}
		
		int get_mirror_count()
		{
			return ami.invoke(&MirrorServiceInterface::get_mirror_count);
		}

	private:
		AsynchronousMethodInvoker<MirrorServiceInterface> ami;
	};

}

using namespace CYMO;

//MirrorService

MirrorService::MirrorService(const QString &name) : Service(name),
_initialised(false),
_started(false)
{
	_wrapper = new MirrorServiceWrapper(AsynchronousMethodEventQueue::instance(), this);
}

MirrorService::~MirrorService()
{
	_clear();
	delete _wrapper;
}

QStringList MirrorService::accepted_events()
{
	return QStringList();
}

void MirrorService::event(Event *event)
{
	return;
}

void MirrorService::get_statistics(KeyValueList &stats)
{
	//TODO
}

bool MirrorService::initialise(const KeyValueList &params)
{
	if (_started)
		return false;	
	_initialised = true;
	return _initialised;
}

bool MirrorService::is_started() const
{
	return _started;
}

MirrorServiceInterface *MirrorService::service_interface()
{
	return _started ? _wrapper : NULL;
}

void MirrorService::start()
{
	if (!_initialised || _started)
		return;	
	_started = true;
}

void MirrorService::stop()
{
	if (!_initialised || !_started)
		return;	
	for (int i = 0; i < _mirrors.size(); i++)
		_mirrors[i]->activate(false);
	_started = false;
}

void MirrorService::pre_update(float elapsed_time)
{
	if (!_started)
		return;
	Ogre::Camera *camera = World::instance()->_get_camera();
	for (int i = 0; i < _mirrors.size(); i++) {
		Mirror *mirror = _mirrors[i];
		if (camera) {
			const bool is_active = mirror->is_active();
			const bool must_active = mirror->is_visible(*camera);
			if (is_active != must_active) {
				mirror->activate(must_active, camera);
				qDebug() << "[MirrorService::pre_update] mirror " + mirror->name() + " is " + (must_active ? "actived" : "desactived");
			}
		}
		else
			mirror->activate(false);
	}		
}

void MirrorService::update(float elapsed_time)
{
}

void MirrorService::_clear()
{
	stop();
	for (int i = 0; i < _mirrors.size(); i++)
		delete _mirrors[i];
	_mirrors.clear();
	_mirror_names.clear();
}	

Mirror *MirrorService::create_mirror(QString name, QSize texture_size)
{
	if (_mirror_names.contains(name)) {
		qWarning() << "[MirrorService::create_mirror] mirror " + name + " is already defined";
		return NULL;
	}
	Mirror *mirror = new Mirror(name, texture_size);
	_mirrors.append(mirror);
	_mirror_names.insert(name, mirror);
	return mirror;
}

void MirrorService::destroy_mirror(const QString name)
{
	Mirror *mirror = _mirror_names.value(name, NULL);
	if (mirror) {
		_mirror_names.remove(name);
		const int index = _mirrors.indexOf(mirror);
		if (index >= 0)
			_mirrors.remove(index);
		delete mirror;
	}
}

Mirror *MirrorService::get_mirror_by_index(int index)
{
	if (index >= 0 && index < _mirrors.size())
		return _mirrors[index];
	return NULL;
}

Mirror *MirrorService::get_mirror_by_name(const QString name)
{
	return _mirror_names.value(name, NULL);
}

int MirrorService::get_mirror_count()
{
	return _mirrors.size();
}