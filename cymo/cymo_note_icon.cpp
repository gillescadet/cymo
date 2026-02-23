//Gilles Cadet (March 2010)

//KEEP OGRE HEADERS ON TOP BECAUSE THERE IS A CONFLICT WITH SYSTEM NAME
//OGRE_BEGIN
#include "OgreEntity.h"
#include "OgreSceneNode.h"
//OGRE_END

#include "cymo_note_icon.h"

using namespace CYMO;

NoteIcon::NoteIcon(const QString &name, const QString &mesh_name, bool indicator) : MeshIcon(name, mesh_name, indicator),
_rotation_factor(-2.0f)
{
}

NoteIcon::~NoteIcon()
{
}


void NoteIcon::_on_set_state(int state)
{
	switch (state) {
		case 0: 
			set_auto_update(true, 0, 1);
			_entities[0]->setMaterialName("note_state0"); 						
			hide_title();
			_reset();
			break;
		case 1: 			
			set_auto_update(true, 0, 1);
			_entities[0]->setMaterialName("note_state1"); 						
			show_title();			
			break;
		case 4:		
			set_auto_update(true, 4, 1);
			_entities[0]->setMaterialName("note_state1"); 						
			show_title();
			_reset();
			break;
	}	
}

void NoteIcon::_init_state()
{
	set_state(0);
}

void NoteIcon::update(float delta_time)
{	
	Icon::update(delta_time);
	if (!is_visible())
		return;	
	switch (get_state()) {
		case 0: 
			_node->rotate(Ogre::Vector3::UNIT_Y, Ogre::Radian(Ogre::Degree(_rotation_speed)) * delta_time);
			break;
		case 1: 
			_node->rotate(Ogre::Vector3::UNIT_Y, Ogre::Radian(Ogre::Degree(_rotation_speed)) * delta_time * _rotation_factor);
			break;
	}
}