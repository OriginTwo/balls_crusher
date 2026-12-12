#include <iostream>

#include <raylib.h>

int main() {
	SetTraceLogLevel(LOG_NONE);
	SetConfigFlags(FLAG_VSYNC_HINT);
	InitWindow(500, 750, "Hello Window");

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);

		DrawCircleV(GetMousePosition(), 64.0f, MAGENTA);

		DrawFPS(0, 0);
		EndDrawing();
	}

	CloseWindow();
}
