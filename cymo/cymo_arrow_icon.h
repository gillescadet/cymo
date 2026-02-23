//Gilles Cadet (March 2010)

#ifndef CYMO_ARROW_ICON_H
#define CYMO_ARROW_ICON_H

#include "cymo_precompiler.h"

#include "cymo_mesh_icon.h"

namespace CYMO
{

	//ArrowIcon
	class ArrowIcon : public MeshIcon
	{
	public: //overriden from Icon
		void update(float delta_time);

	protected:
		ArrowIcon(const QString &name, const QString &mesh_name, bool indicator);
		virtual ~ArrowIcon();

	protected: //overriden from Icon
		void _init_state();
		void _on_set_state(int state);
	
	private:
		float _move_limit;
		float _move_sens;

		friend class IconManager;
	};

}

#endif //CYMO_ARROW_ICON_H