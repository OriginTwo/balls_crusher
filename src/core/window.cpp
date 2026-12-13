#include <raylib.h>
#include <raymath.h>

#include "window.h"

namespace {
	i32 curr_index = Window::DEFAULT_INDEX;
	Camera2D camera{{}, {}, 0.0f, 1.0f};

	void set_size(i32 index) {
		Vector2 pos = GetWindowPosition();
		Vector2 old_size = {f32(Window::WIDTHS[curr_index]), f32(Window::HEIGHTS[curr_index])};
		SetWindowSize(Window::WIDTHS[index], Window::HEIGHTS[index]);
		Vector2 new_size = {f32(Window::WIDTHS[index]), f32(Window::HEIGHTS[index])};
		pos -= (new_size - old_size)/2.0f;
		SetWindowPosition(i32(pos.x), i32(pos.y));

		curr_index = index;
		camera.zoom = new_size.x/f32(Window::WIDTHS[Window::DEFAULT_INDEX]);
	}
}

bool Window::increase_size() {
	if (curr_index < Window::NUM_SIZES - 1) {
		set_size(curr_index + 1);
		return true;
	}
	return false;
}

bool Window::decrease_size() {
	if (curr_index > 0) {
		set_size(curr_index - 1);
		return true;
	}
	return false;
}

void Window::get_size(i32 &w, i32 &h) {
	w = Window::WIDTHS[curr_index];
	h = Window::HEIGHTS[curr_index];
}

Camera2D Window::get_camera() {
	return camera;
}
