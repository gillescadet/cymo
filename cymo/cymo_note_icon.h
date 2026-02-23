//Gilles Cadet (March 2010)

#ifndef CYMO_NOTE_ICON_H
#define CYMO_NOTE_ICON_H

#include "cymo_precompiler.h"

#include "cymo_mesh_icon.h"

namespace CYMO
{

	//NoteIcon
	class NoteIcon : public MeshIcon
	{
	public: //overriden from Icon		
		void update(float delta_time);

	protected:
		NoteIcon(const QString &name, const QString &mesh_name, bool indicator);
		virtual ~NoteIcon();

	protected: //overriden from Icon
		void _init_state();
		void _on_set_state(int state);
	
	private:
		float _rotation_factor;

		friend class IconManager;
	};

}

#endif //CYMO_NOTE_ICON_H