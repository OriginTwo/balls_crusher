#include "core/core.h"
#include "scene_menu/scene_menu.h"
#include "scene_game/scene_game.h"
#include "global.h"

#include <raylib.h>

#include <iostream>

int main() {
	Global.load_save();
	Window::set_initial_index(
		(Global.save.window_size_index == -1) ?
		Window::DEFAULT_INDEX : Global.save.window_size_index
	);

	SetTraceLogLevel(LOG_NONE);
	SetConfigFlags(FLAG_VSYNC_HINT);
	InitWindow(
		Window::WIDTHS[Window::curr_index],
		Window::HEIGHTS[Window::curr_index],
		"Balls Crusher"
	);
	InitAudioDevice();

	SetExitKey(KEY_NULL);

	Random::init();
	Asset::load();
	Audio::init(
		Global.save.master_volume,
		Global.save.effects_volume,
		Global.save.music_volume
	);

	SetWindowIcon(Asset::get_image(Image_ID::Icon));

	Global.world_w = f32(Window::WIDTHS[Window::DEFAULT_INDEX]);
	Global.world_h = f32(Window::HEIGHTS[Window::DEFAULT_INDEX]);

	Global.scene = new Scene_Menu();

	Audio::play_music(Music_ID::Moonlight);

	while (Global.app_running) {
		Global.app_running = !WindowShouldClose();

		f32 dt = GetFrameTime();
		Global.scene->tick(dt);
		Audio::tick();

		BeginDrawing();
		ClearBackground({28, 28, 28, 255});

		BeginMode2D(Window::get_camera());
		Global.scene->draw();
		EndMode2D();

		EndDrawing();
	}

	delete Global.scene;

	Audio::deinit();
	Asset::unload();

	CloseAudioDevice();
	CloseWindow();
}
