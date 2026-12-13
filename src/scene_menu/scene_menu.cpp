#include <filesystem>

#include <raylib.h>

#include "../core/core.h"
#include "../global.h"
#include "scene_menu.h"

#include "../scene_game/scene_game.h"

namespace {
	constexpr Color COL_YELLOW = {224, 174, 92, 255};
	constexpr Color COL_RED = {207, 62, 65, 255};

	constexpr f32 DELETE_SAVE_DECAY = 5.0f;
	constexpr f32 DELETE_SAVE_DURATION = 2.0f;
	constexpr f32 DELETE_SAVE_COOLDOWN = 2.0f;

	constexpr f32 SCORE_FONT_SIZE = 38.0f;
	constexpr f32 MENU_FONT_SIZE = 58.0f;

	constexpr const char *MENUS[] = {
		"New Game",
		"Options",
		"Quit Game"
	};

	enum {
		MENU_NEW_GAME,
		MENU_OPTIONS,
		MENU_QUIT_GAME,
		NUM_MENUS,
	};

	constexpr f32 OPTION_FONT_SIZE = 40.0f;

	enum {
		OPTION_WINDOW_SIZE,
		OPTION_AUDIO_MASTER,
		OPTION_AUDIO_EFFECTS,
		OPTION_AUDIO_MUSIC,
		OPTION_DELETE_SAVE,
		NUM_OPTIONS,
	};
}

Scene_Menu::Scene_Menu() {
}

Scene_Menu::~Scene_Menu() {
}

void Scene_Menu::tick(f32 dt) {
	switch (m_state) {
	case State::Menu: state_menu_tick(dt); break;
	case State::Options: state_options_tick(dt); break;
	}
}

void Scene_Menu::draw() {
	switch (m_state) {
	case State::Menu: state_menu_draw(); break;
	case State::Options: state_options_draw(); break;
	}
}

void Scene_Menu::state_menu_tick(f32 dt) {
	if (IsKeyPressed(KEY_UP) && m_menu_index > 0) {
		Audio::play_sound(Sound_ID::Ui_Selected);
		m_menu_index--;
	}
	if (IsKeyPressed(KEY_DOWN) && m_menu_index < NUM_MENUS - 1) {
		Audio::play_sound(Sound_ID::Ui_Selected);
		m_menu_index++;
	}

	if (IsKeyPressed(KEY_SPACE)) {
		switch (m_menu_index) {
		case MENU_NEW_GAME: {
			Audio::play_sound(Sound_ID::Ui_Accepted);
			delete Global.scene;
			Global.scene = new Scene_Game();
		} break;

		case MENU_OPTIONS: {
			Audio::play_sound(Sound_ID::Ui_Accepted);
			m_state = State::Options;
		} break;

		case MENU_QUIT_GAME: {
			Global.app_running = false;
		} break;
		}
	}
}

void Scene_Menu::state_menu_draw() {
	f32 x = Global.world_w*0.5f;
	f32 y = Global.world_w*0.25f;

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		"BALL", {x, y}, 150.0f, COL_YELLOW
	);

	y += 90.0f;

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		"CRUSHER", {x, y}, 80.0f, COL_RED
	);

	y += 55.0f;

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Italic,
		TextFormat("High score: %u", Global.save.high_score),
		{x, y}, SCORE_FONT_SIZE, {200, 200, 200, 255}
	);

	y += SCORE_FONT_SIZE;

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Italic,
		TextFormat("Last score: %u", Global.save.last_score),
		{x, y}, SCORE_FONT_SIZE, {200, 200, 200, 255}
	);

	y = Global.world_h*0.65f;
	for (i32 i = 0; i < NUM_MENUS; i++) {
		Draw::text_centered(
			Font_ID::Averia_Sans_Libre_Regular,
			MENUS[i],
			{x, y + MENU_FONT_SIZE*f32(i)},
			MENU_FONT_SIZE,
			RAYWHITE
		);
	}

	f32 offset = Global.world_w*0.3f - std::sinf(f32(GetTime())*8.0f)*6.0f;
	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		">",
		{x - offset, y + MENU_FONT_SIZE*f32(m_menu_index)},
		MENU_FONT_SIZE,
		COL_YELLOW
	);
	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		"<",
		{x + offset, y + MENU_FONT_SIZE*f32(m_menu_index)},
		MENU_FONT_SIZE,
		COL_YELLOW
	);

	Draw::text_bottom(
		Font_ID::Averia_Sans_Libre_Regular,
		"v1.0.0",
		{4.0f, Global.world_h - 4.0f},
		24.0f,
		{144, 144, 144, 255}
	);
}

void Scene_Menu::state_options_tick(f32 dt) {
	if (IsKeyPressed(KEY_ESCAPE)) {
		Audio::play_sound(Sound_ID::Ui_Accepted);

		Global.save.window_size_index = Window::curr_index;
		Global.save.master_volume = Audio::get_master_volume();
		Global.save.effects_volume = Audio::get_effects_volume();
		Global.save.music_volume = Audio::get_music_volume();
		Global.write_save();

		m_state = State::Menu;
	}

	if (IsKeyPressed(KEY_UP) && m_option_index > 0) {
		Audio::play_sound(Sound_ID::Ui_Selected);
		m_option_index--;
	}
	if (IsKeyPressed(KEY_DOWN) && m_option_index < NUM_OPTIONS - 1) {
		Audio::play_sound(Sound_ID::Ui_Selected);
		m_option_index++;
	}

	m_delete_save_cooldown -= dt;
	if (m_delete_save_cooldown < 0.0f) m_delete_save_cooldown = 0.0f;

	switch (m_option_index) {
	case OPTION_WINDOW_SIZE: {
		i32 new_index = Window::curr_index;
		if (IsKeyPressed(KEY_LEFT)) new_index--;
		if (IsKeyPressed(KEY_RIGHT)) new_index++;
		if (Window::set_size(new_index)) {
			Audio::play_sound(Sound_ID::Ui_Selected);
		}
	} break;

	case OPTION_AUDIO_MASTER: {
		i32 new_volume = Audio::get_master_volume();
		if (IsKeyPressed(KEY_LEFT)) new_volume -= 5;
		if (IsKeyPressed(KEY_RIGHT)) new_volume += 5;
		if (Audio::set_master_volume(new_volume)) {
			Audio::play_sound(Sound_ID::Ui_Selected);
		}
	} break;

	case OPTION_AUDIO_EFFECTS: {
		i32 new_volume = Audio::get_effects_volume();
		if (IsKeyPressed(KEY_LEFT)) new_volume -= 5;
		if (IsKeyPressed(KEY_RIGHT)) new_volume += 5;
		if (Audio::set_effects_volume(new_volume)) {
			Audio::play_sound(Sound_ID::Ui_Selected);
		}
	} break;

	case OPTION_AUDIO_MUSIC: {
		i32 new_volume = Audio::get_music_volume();
		if (IsKeyPressed(KEY_LEFT)) new_volume -= 5;
		if (IsKeyPressed(KEY_RIGHT)) new_volume += 5;
		if (Audio::set_music_volume(new_volume)) {
			Audio::play_sound(Sound_ID::Ui_Selected);
		}
	} break;

	case OPTION_DELETE_SAVE: {
		if (IsKeyDown(KEY_SPACE) && m_delete_save_cooldown == 0.0f) {
			if (IsKeyPressed(KEY_SPACE)) {
				Audio::play_sound(Sound_ID::Ui_Accepted);
			}
			m_delete_save_timer += dt;
		} else {
			m_delete_save_timer -= dt*DELETE_SAVE_DECAY;
		}

		if (m_delete_save_timer < 0.0f) {
			m_delete_save_timer = 0.0f;
		} else if (m_delete_save_timer > DELETE_SAVE_DURATION) {
			m_delete_save_timer = DELETE_SAVE_DURATION;
			m_delete_save_cooldown = DELETE_SAVE_COOLDOWN;

			Global.save = {};
			std::filesystem::remove(SAVE_FILE_PATH);
			Audio::play_sound(Sound_ID::Save_Deleted);
		}
	} break;
	}
}

void Scene_Menu::state_options_draw() {
	f32 left_x = Global.world_w*0.2f;
	f32 right_x = Global.world_w*0.8f;
	f32 y = Global.world_h*0.275f;

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		"WINDOW",
		{Global.world_w/2.0f, y},
		OPTION_FONT_SIZE,
		COL_YELLOW
	);

	y += OPTION_FONT_SIZE*0.7f;

	Draw::text_left(
		Font_ID::Averia_Sans_Libre_Regular,
		"Size",
		{left_x, y},
		OPTION_FONT_SIZE,
		RAYWHITE
	);

	i32 win_width, win_height;
	Window::get_size(win_width, win_height);
	Draw::text_right(
		Font_ID::Averia_Sans_Libre_Regular,
		TextFormat("< %dx%d >", win_width, win_height),
		{right_x, y},
		OPTION_FONT_SIZE,
		RAYWHITE
	);

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		"AUDIO",
		{Global.world_w/2.0f, y + OPTION_FONT_SIZE*(2.5f)},
		OPTION_FONT_SIZE,
		COL_YELLOW
	);

	Draw::text_left(
		Font_ID::Averia_Sans_Libre_Regular,
		"Master",
		{left_x, y + OPTION_FONT_SIZE*(3.2f)},
		OPTION_FONT_SIZE,
		RAYWHITE
	);

	Draw::text_right(
		Font_ID::Averia_Sans_Libre_Regular,
		TextFormat("< %d >", Audio::get_master_volume()),
		{right_x, y + OPTION_FONT_SIZE*(3.2f)},
		OPTION_FONT_SIZE,
		RAYWHITE
	);

	Draw::text_left(
		Font_ID::Averia_Sans_Libre_Regular,
		"Effects",
		{left_x, y + OPTION_FONT_SIZE*(4.2f)},
		OPTION_FONT_SIZE,
		RAYWHITE
	);

	Draw::text_right(
		Font_ID::Averia_Sans_Libre_Regular,
		TextFormat("< %d >", Audio::get_effects_volume()),
		{right_x, y + OPTION_FONT_SIZE*(4.2f)},
		OPTION_FONT_SIZE,
		RAYWHITE
	);

	Draw::text_left(
		Font_ID::Averia_Sans_Libre_Regular,
		"Music",
		{left_x, y + OPTION_FONT_SIZE*(5.2f)},
		OPTION_FONT_SIZE,
		RAYWHITE
	);

	Draw::text_right(
		Font_ID::Averia_Sans_Libre_Regular,
		TextFormat("< %d >", Audio::get_music_volume()),
		{right_x, y + OPTION_FONT_SIZE*(5.2f)},
		OPTION_FONT_SIZE,
		RAYWHITE
	);

	Rectangle delete_rect;
	delete_rect.width = Global.world_w*0.5f*(m_delete_save_timer/DELETE_SAVE_DURATION),
	delete_rect.height = OPTION_FONT_SIZE*1.6f,
	delete_rect.x = Global.world_w*0.25f,
	delete_rect.y = y + OPTION_FONT_SIZE*(7.7f) - delete_rect.height/2.0f,
	DrawRectangleRec(delete_rect, COL_YELLOW);

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		"Delete Save",
		{Global.world_w/2.0f, y + OPTION_FONT_SIZE*(7.7f)},
		OPTION_FONT_SIZE,
		COL_RED
	);

	f32 offset = Global.world_w*0.07f - std::sinf(f32(GetTime())*8.0f)*6.0f;
	f32 y_mul = 0.0f;

	if (OPTION_AUDIO_MASTER <= m_option_index && m_option_index <= OPTION_AUDIO_MUSIC) {
		y_mul = 3.2f + f32(m_option_index - OPTION_AUDIO_MASTER);
	} else if (m_option_index == OPTION_DELETE_SAVE) {
		y_mul = 7.2f;
	}

	Draw::text_right(
		Font_ID::Averia_Sans_Libre_Bold,
		">",
		{left_x - offset, y + OPTION_FONT_SIZE*y_mul},
		OPTION_FONT_SIZE,
		COL_YELLOW
	);
	Draw::text_left(
		Font_ID::Averia_Sans_Libre_Bold,
		"<",
		{right_x + offset, y + OPTION_FONT_SIZE*y_mul},
		OPTION_FONT_SIZE,
		COL_YELLOW
	);
}
