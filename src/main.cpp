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

	SetExitKey(KEY_NULL);

	Random::init();
	Asset::load();
	Audio::init();

	Global.world_w = f32(Window::WIDTHS[win_size]);
	Global.world_h = f32(Window::HEIGHTS[win_size]);

	Global.scene = new Scene_Menu();

	while (Global.app_running) {
		Global.app_running = !WindowShouldClose();

		f32 dt = GetFrameTime();
		Global.scene->tick(dt);
		Audio::tick();

		BeginDrawing();
		ClearBackground(BLACK);

		BeginMode2D(Window::get_camera());
		Global.scene->draw();
		EndMode2D();

		DrawFPS(0, 0);
		EndDrawing();
	}

	delete Global.scene;

	Audio::deinit();
	Asset::unload();

	CloseAudioDevice();
	CloseWindow();
}
