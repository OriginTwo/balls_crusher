#include "draw.h"

void Draw::text_left(
	Font_ID id,
	const char *text,
	Vector2 pos,
	f32 size,
	Color color
) {
	DrawTextEx(Asset::get_font(id), text, pos, size, 0.0f, color);
}

void Draw::text_right(
	Font_ID id,
	const char *text,
	Vector2 pos,
	f32 size,
	Color color
) {
	Font font = Asset::get_font(id);
	Vector2 final_pos = pos;
	Vector2 text_size = MeasureTextEx(font, text, size, 0.0f);
	final_pos.x -= text_size.x;
	DrawTextEx(font, text, final_pos, size, 0.0f, color);
}

void Draw::text_bottom(
	Font_ID id,
	const char *text,
	Vector2 pos,
	f32 size,
	Color color
) {
	Font font = Asset::get_font(id);
	Vector2 final_pos = pos;
	Vector2 text_size = MeasureTextEx(font, text, size, 0.0f);
	final_pos.y -= text_size.y;
	DrawTextEx(font, text, final_pos, size, 0.0f, color);
}

void Draw::text_centered(
	Font_ID id,
	const char *text,
	Vector2 pos,
	f32 size,
	Color color
) {
	Font font = Asset::get_font(id);
	Vector2 final_pos = pos;
	Vector2 text_size = MeasureTextEx(font, text, size, 0.0f);
	final_pos.x -= text_size.x/2.0f;
	final_pos.y -= text_size.y/2.0f;
	DrawTextEx(font, text, final_pos, size, 0.0f, color);
}
