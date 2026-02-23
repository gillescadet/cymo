//Gilles Cadet (August 2009)

#ifndef CYMO_INPUT_EVENT_STATE_H
#define CYMO_INPUT_EVENT_STATE_H

#include "cymo_precompiler.h"

#include <QHash>

namespace CYMO
{

	//ButtonState
	enum ButtonState
	{
		BS_UP,
		BS_DOWN		
	};

	//InputEventState
	class InputEventState
	{
	public:
		InputEventState() {}

	public:
		void clear() { _key.clear(); _mouse.clear(); }
		ButtonState key(int code) const { return _key[code]; }
		ButtonState mouse(int code) const { return _mouse[code]; }
		void set_key(int code, ButtonState state) { _key[code] = state; }
		void set_mouse(int code, ButtonState state) { _mouse[code] = state; }

	private:
		QHash<int, ButtonState> _key;
		QHash<int, ButtonState> _mouse;
	};

}

#endif //CYMO_INPUT_EVENT_STATE_H