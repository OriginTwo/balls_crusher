#pragma once

#include <string>

#include <raylib.h>

#include "define.h"
#include "asset.h"

namespace Draw {
	void text_left(Font_ID id, const char *text, Vector2 pos, f32 size, Color color);
	void text_right(Font_ID id, const char *text, Vector2 pos, f32 size, Color color);
	void text_bottom(Font_ID id, const char *text, Vector2 pos, f32 size, Color color);
	void text_centered(Font_ID id, const char *text, Vector2 pos, f32 size, Color color);
}
