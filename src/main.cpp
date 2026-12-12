#include <iostream>

#include <raylib.h>

#include "define.h"
#include "random.h"
#include "global.h"
#include "input.h"
#include "asset.h"
#include "crusher.h"
#include "ball.h"

int main() {
	constexpr i32 WIN_WIDTHS[]  = {300, 400, 500, 600, 700};
	constexpr i32 WIN_HEIGHTS[] = {450, 600, 750, 900, 1050};
	constexpr i32 NUM_WIN_SIZES = sizeof(WIN_WIDTHS)/sizeof(WIN_WIDTHS[0]);
	constexpr i32 DEFAULT_WIN_SIZE = 2;

	i32 win_size = DEFAULT_WIN_SIZE;

	SetTraceLogLevel(LOG_NONE);
	SetConfigFlags(FLAG_VSYNC_HINT);
	InitWindow(WIN_WIDTHS[win_size], WIN_HEIGHTS[win_size], "Ball Crusher");
	InitAudioDevice();

	Random::init();
	Asset::load();

	Crusher crusher;
	Ball_Manager ball_man(crusher);

	Global.world_w = f32(WIN_WIDTHS[DEFAULT_WIN_SIZE]);
	Global.world_h = f32(WIN_HEIGHTS[DEFAULT_WIN_SIZE]);

	Camera2D cam{};
	cam.zoom = 1.0f;

	while (!WindowShouldClose()) {
		i32 prev_win_size = win_size;
		if (IsKeyPressed(KEY_MINUS)) {
			win_size = (win_size + NUM_WIN_SIZES - 1)%NUM_WIN_SIZES;
		}
		if (IsKeyPressed(KEY_EQUAL)) {
			win_size = (win_size + 1)%NUM_WIN_SIZES;
		}

		if (win_size != prev_win_size) {
			Vector2 pos = GetWindowPosition();
			Vector2 old_size = {f32(WIN_WIDTHS[prev_win_size]), f32(WIN_HEIGHTS[prev_win_size])};
			SetWindowSize(WIN_WIDTHS[win_size], WIN_HEIGHTS[win_size]);
			Vector2 new_size = {f32(WIN_WIDTHS[win_size]), f32(WIN_HEIGHTS[win_size])};
			pos -= (new_size - old_size)/2.0f;
			SetWindowPosition(i32(pos.x), i32(pos.y));

			cam.zoom = new_size.x/f32(WIN_WIDTHS[DEFAULT_WIN_SIZE]);
		}

		f32 dt = GetFrameTime();

		Input::tick();

		crusher.tick(dt);
		ball_man.tick(dt);

		BeginDrawing();
		ClearBackground(BLACK);

		BeginMode2D(cam);
		crusher.draw();
		ball_man.draw();
		EndMode2D();

		DrawFPS(0, 0);
		EndDrawing();
	}

	Asset::unload();

	CloseAudioDevice();
	CloseWindow();
}
