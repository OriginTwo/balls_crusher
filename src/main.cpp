#include <iostream>

#include <raylib.h>

#include "define.h"
#include "random.h"
#include "global.h"
#include "crusher.h"
#include "ball.h"

int main() {
	SetTraceLogLevel(LOG_NONE);
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
	InitWindow(500, 750, "Hello Window");

	Random::init();

	Crusher crusher;
	Ball_Manager ball_man(crusher);

	while (!WindowShouldClose()) {
		// if (IsKeyPressed(KEY_SPACE)) {
		// 	Vector2 pos = GetWindowPosition();
		// 	Vector2 old_size = {f32(GetScreenWidth()), f32(GetScreenHeight())};
		// 	SetWindowSize(600, 900);
		// 	Vector2 new_size = {f32(GetScreenWidth()), f32(GetScreenHeight())};
		// 	pos -= (new_size - old_size)/2.0f;
		// 	SetWindowPosition(i32(pos.x), i32(pos.y));
		// }

		f32 dt = GetFrameTime();

		crusher.tick(dt);
		ball_man.tick(dt);

		BeginDrawing();
		ClearBackground(BLACK);

		Global.win_size = {f32(GetScreenWidth()), f32(GetScreenHeight())};

		crusher.draw();
		ball_man.draw();

		DrawFPS(0, 0);
		EndDrawing();
	}

	CloseWindow();
}
