//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_arrow_icon.h"

using namespace CYMO;

ArrowIcon::ArrowIcon(const QString &name, const QString &mesh_name, bool indicator) : MeshIcon(name, mesh_name, indicator),
_move_limit(0.2f),
_move_sens(1.0f)
{
	_active_rotation = false;
}

ArrowIcon::~ArrowIcon()
{
}

void ArrowIcon::_on_set_state(int state)
{
	switch (state) {
		case 0: 
			_entities[0]->setMaterialName("arrow_state0"); 
			_reset();
			break;
		case 1: 
			_entities[0]->setMaterialName("arrow_state1"); 
			_reset();
			break;
	}	
}

void ArrowIcon::_init_state()
{
	set_state(0);
}

void ArrowIcon::update(float delta_time)
{
	Icon::update(delta_time);
	if (!is_visible())
		return;
	switch (get_state()) {
		case 0:
			break;
		case 1: 
			float height = _node->getPosition().y + _translation_speed * delta_time * _move_sens * 2;
			if (height >= _move_limit) {
				_move_sens = -1.0f;
				height = _move_limit;
			}
			else if (height < 0.0f) {
				_move_sens = 1.0f;
				height = 0.0f;
			}
			_node->setPosition(0, height, 0);
			break;
	}
}