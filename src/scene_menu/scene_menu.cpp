#include "../core/core.h"
#include "../global.h"
#include "scene_menu.h"
#include "../scene_game/scene_game.h"

namespace {
	constexpr f32 FONT_SIZE = 58.0f;

	constexpr const char *OPTIONS[] = {
		"New Game",
		"Settings",
		"Quit Game"
	};

	enum {
		OPTION_NEW_GAME,
		OPTION_SETTINGS,
		OPTION_QUIT_GAME,
		NUM_OPTIONS,
	};
}

Scene_Menu::Scene_Menu() {
}

Scene_Menu::~Scene_Menu() {
}

void Scene_Menu::tick(f32 dt) {
	if (IsKeyPressed(KEY_SPACE)) {
		switch (m_menu_index) {
		case OPTION_NEW_GAME: {
			delete Global.scene;
			Global.scene = new Scene_Game();
		} break;

		case OPTION_SETTINGS: {
		} break;

		case OPTION_QUIT_GAME: {
			Global.app_running = false;
		} break;
		}
	}

	if (IsKeyPressed(KEY_UP) && m_menu_index > 0) {
		m_menu_index--;
	}
	if (IsKeyPressed(KEY_DOWN) && m_menu_index < NUM_OPTIONS - 1) {
		m_menu_index++;
	}
}

void Scene_Menu::draw() {
	f32 x = Global.world_w*0.5f;
	f32 y = Global.world_h*0.6f;

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		"BALL",
		{x, Global.world_h*0.25f},
		150.0f,
		{224, 174, 92, 255}
	);
	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		"CRUSHER",
		{x, Global.world_h*0.25f + 90.0f},
		80.0f,
		{207, 62, 65, 255}
	);

	for (i32 i = 0; i < NUM_OPTIONS; i++) {
		Draw::text_centered(
			Font_ID::Averia_Sans_Libre_Regular,
			OPTIONS[i],
			{x, y + FONT_SIZE*f32(i)},
			FONT_SIZE,
			RAYWHITE
		);
	}

	f32 offset = Global.world_w*0.3f - std::sinf(f32(GetTime())*8.0f)*6.0f;
	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		">",
		{x - offset, y + FONT_SIZE*f32(m_menu_index)},
		FONT_SIZE,
		RAYWHITE
	);
	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		"<",
		{x + offset, y + FONT_SIZE*f32(m_menu_index)},
		FONT_SIZE,
		RAYWHITE
	);

	Draw::text_bottom(
		Font_ID::Averia_Sans_Libre_Regular,
		"v1.0.0",
		{4.0f, Global.world_h - 4.0f},
		24.0f,
		{144, 144, 144, 255}
	);
}
