#pragma once

#include <raylib.h>

#include "define.h"

namespace Window {
	constexpr i32 WIDTHS[]  = {300, 400, 500, 600, 700};
	constexpr i32 HEIGHTS[] = {450, 600, 750, 900, 1050};
	constexpr i32 NUM_SIZES = sizeof(WIDTHS)/sizeof(WIDTHS[0]);
	constexpr i32 DEFAULT_INDEX = 2;

	extern i32 curr_index;

	void set_initial_index(i32 index);
	// return true if size changed
	bool set_size(i32 new_index);
	void get_size(i32 &w, i32 &h);
	Camera2D get_camera();
}
