#include <iostream>

#include <raylib.h>

#include "define.h"
#include "crusher.h"

int main() {
	SetTraceLogLevel(LOG_NONE);
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
	InitWindow(500, 750, "Hello Window");

	Crusher crusher;

	while (!WindowShouldClose()) {
		f32 dt = GetFrameTime();

		crusher.tick(dt);

		BeginDrawing();
		ClearBackground(BLACK);

		crusher.draw();

		DrawFPS(0, 0);
		EndDrawing();
	}

	CloseWindow();
}
