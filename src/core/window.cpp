#include <raylib.h>
#include <raymath.h>

#include "window.h"

namespace {
	Camera2D camera{{}, {}, 0.0f, 1.0f};
}

i32 Window::curr_index = Window::DEFAULT_INDEX;

void Window::set_initial_index(i32 index) {
	Window::curr_index = index;
	camera.zoom = f32(Window::WIDTHS[Window::curr_index])/f32(Window::WIDTHS[Window::DEFAULT_INDEX]);
}

bool Window::set_size(i32 new_index) {
	if (Window::curr_index != new_index && 0 <= new_index && new_index < Window::NUM_SIZES) {
		Vector2 pos = GetWindowPosition();
		Vector2 old_size = {f32(Window::WIDTHS[Window::curr_index]), f32(Window::HEIGHTS[Window::curr_index])};
		SetWindowSize(Window::WIDTHS[new_index], Window::HEIGHTS[new_index]);
		Vector2 new_size = {f32(Window::WIDTHS[new_index]), f32(Window::HEIGHTS[new_index])};
		pos -= (new_size - old_size)/2.0f;
		SetWindowPosition(i32(pos.x), i32(pos.y));

		Window::curr_index = new_index;
		camera.zoom = new_size.x/f32(Window::WIDTHS[Window::DEFAULT_INDEX]);

		return true;
	}
	return false;
}

void Window::get_size(i32 &w, i32 &h) {
	w = Window::WIDTHS[Window::curr_index];
	h = Window::HEIGHTS[Window::curr_index];
}

Camera2D Window::get_camera() {
	return camera;
}
