#include <iostream>

#include <raylib.h>

#include "core/core.h"
#include "scene_menu/scene_menu.h"
#include "scene_game/scene_game.h"
#include "global.h"

int main() {
	i32 win_size = Window::DEFAULT_INDEX;

	SetTraceLogLevel(LOG_NONE);
	SetConfigFlags(FLAG_VSYNC_HINT);
	InitWindow(Window::WIDTHS[win_size], Window::HEIGHTS[win_size], "Ball Crusher");
	InitAudioDevice();

	Random::init();
	Asset::load();

	Global.world_w = f32(Window::WIDTHS[win_size]);
	Global.world_h = f32(Window::HEIGHTS[win_size]);

	Global.scene = new Scene_Menu();

	while (Global.app_running) {
		Global.app_running = !WindowShouldClose();

		i32 prev_win_size = win_size;
		if (IsKeyPressed(KEY_MINUS)) {
			win_size = (win_size + Window::NUM_SIZES - 1)%Window::NUM_SIZES;
		}
		if (IsKeyPressed(KEY_EQUAL)) {
			win_size = (win_size + 1)%Window::NUM_SIZES;
		}

		if (win_size != prev_win_size) {
			Window::set_size(win_size);
		}

		f32 dt = GetFrameTime();

		Global.scene->tick(dt);

		BeginDrawing();
		ClearBackground(BLACK);

		BeginMode2D(Window::get_camera());
		Global.scene->draw();
		EndMode2D();

		DrawFPS(0, 0);
		EndDrawing();
	}

	delete Global.scene;

	Asset::unload();

	CloseAudioDevice();
	CloseWindow();
}
