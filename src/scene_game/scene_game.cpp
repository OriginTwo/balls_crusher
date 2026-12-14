#include "../core/core.h"
#include "../global.h"
#include "scene_game.h"
#include "input.h"
#include "../scene_menu/scene_menu.h"

#include <raymath.h>

namespace {
	constexpr f32 MAX_SHAKE_OFFSET = 15.0f;
	constexpr f32 SHAKE_DECAY = 2.0f;
	constexpr f32 SHAKE_TIME_FOR_NEW_OFFSET = 0.05f;

	constexpr const char *PAUSEDS[] = {
		"Resume",
		"Restart",
		"Main Menu"
	};

	enum {
		PAUSED_RESUME,
		PAUSED_RESTART,
		PAUSED_MAIN_MENU,
		NUM_PAUSEDS,
	};

	constexpr f32 PAUSED_FONT_SIZE = 48.0f;
}

Scene_Game::Scene_Game() : m_ball_man(&m_crusher) {
	Global.score = 0;
}

Scene_Game::~Scene_Game() {
}

void Scene_Game::tick(f32 dt) {
	switch (m_state) {
	case State::Normal: normal_tick(dt); break;
	case State::Paused: paused_tick(dt); break;
	case State::Game_Over: game_over_tick(dt); break;
	}
}

void Scene_Game::draw() {
	m_crusher.draw(m_shake_offset);
	m_ball_man.draw(m_shake_offset);

	m_crusher.draw_particle(m_shake_offset);
	m_ball_man.draw_particle(m_shake_offset);

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		TextFormat("%u", Global.score),
		{Global.world_w/2.0f, Global.world_h - 64.0f},
		64.0f + 64.0f*m_score_text_anim_scale,
		RAYWHITE
	);

	if (m_state == State::Paused) {
		paused_draw();
	}
}

void Scene_Game::normal_tick(f32 dt) {
	m_input.tick();

	if (IsKeyPressed(KEY_ESCAPE)) {
		Audio::play_sound(Sound_ID::Ui_Accepted);
		m_state = State::Paused;
		m_paused_index = 0;
	}

	u32 prev_score = Global.score;

	if (m_crusher.tick(dt, m_input)) {
		m_shake_strength = 0.4f;
	}

	if (m_ball_man.tick(dt)) {
		Audio::play_sound(Sound_ID::Game_Over);
		m_state = State::Game_Over;
		m_input.clear();
		m_ball_man.game_over();
	}

	if (m_shake_strength > 0.0f) {
		m_shake_timer += dt;
		m_shake_strength -= dt*SHAKE_DECAY;
		if (m_shake_timer > SHAKE_TIME_FOR_NEW_OFFSET) {
			m_shake_timer -= SHAKE_TIME_FOR_NEW_OFFSET;
			m_shake_offset = MAX_SHAKE_OFFSET*m_shake_strength*Vector2{
				Random::rand_float()*2.0f - 1.0f,
				Random::rand_float()*2.0f - 1.0f,
			};
		}
		if (m_shake_strength <= 0.0f) {
			m_shake_strength = 0.0f;
			m_shake_offset = {};
		}
	}

	m_score_text_anim_scale -= dt*5.0f;
	if (Global.score != prev_score) m_score_text_anim_scale = 1.0f;
	if (m_score_text_anim_scale <= 0.0f) m_score_text_anim_scale = 0.0f;
}

void Scene_Game::paused_tick(f32 dt) {
	if (m_paused_going_to_normal) {
		m_paused_to_normal_timer -= dt;
		if (m_paused_to_normal_timer <= 0.0f) {
			m_paused_going_to_normal = false;
			m_state = State::Normal;
		}
		return;
	}

	if (IsKeyPressed(KEY_ESCAPE)) {
		Audio::play_sound(Sound_ID::Ui_Accepted);
		m_paused_going_to_normal = true;
		m_paused_to_normal_timer = 3.0f;
	}

	if (IsKeyPressed(KEY_UP) && m_paused_index > 0) {
		Audio::play_sound(Sound_ID::Ui_Selected);
		m_paused_index--;
	}
	if (IsKeyPressed(KEY_DOWN) && m_paused_index < NUM_PAUSEDS - 1) {
		Audio::play_sound(Sound_ID::Ui_Selected);
		m_paused_index++;
	}

	if (IsKeyPressed(KEY_SPACE)) {
		Audio::play_sound(Sound_ID::Ui_Accepted);

		switch (m_paused_index) {
		case PAUSED_RESUME: {
			m_paused_going_to_normal = true;
			m_paused_to_normal_timer = 3.0f;
		} break;

		case PAUSED_RESTART: {
			delete Global.scene;
			Global.scene = new Scene_Game();
		} break;

		case PAUSED_MAIN_MENU: {
			delete Global.scene;
			Global.scene = new Scene_Menu();
		} break;
		}
	}
}

void Scene_Game::game_over_tick(f32 dt) {
	m_crusher.tick(dt*2.0f, m_input);
	m_ball_man.tick(dt*5.0f);

	if (m_ball_man.empty()) {
		m_game_over_timer -= dt;
		if (m_game_over_timer <= 0.0f) {
			if (Global.score > Global.save.high_score) Global.save.high_score = Global.score;
			Global.save.last_score = Global.score;
			Global.write_save();

			delete Global.scene;
			Global.scene = new Scene_Menu();
		}
	}
}

void Scene_Game::paused_draw() {
	DrawRectangleRec({0.0f, 0.0f, Global.world_w, Global.world_h}, {0, 0, 0, 150});

	if (m_paused_going_to_normal) {
		Draw::text_centered(
			Font_ID::Averia_Sans_Libre_Bold,
			TextFormat("%d", i32(std::ceilf(m_paused_to_normal_timer))),
			{Global.world_w/2.0f, Global.world_h/2.0f},
			108.0f, COL_YELLOW
		);
	} else {
		f32 x = Global.world_w*0.5f;
		f32 y = Global.world_h*0.35f;

		Draw::text_centered(
			Font_ID::Averia_Sans_Libre_Bold,
			"PAUSED",
			{x, y},
			80.0f, COL_YELLOW
		);

		y += 95.0f;

		for (i32 i = 0; i < NUM_PAUSEDS; i++) {
			Draw::text_centered(
				Font_ID::Averia_Sans_Libre_Regular,
				PAUSEDS[i],
				{x, y + PAUSED_FONT_SIZE*f32(i)},
				PAUSED_FONT_SIZE,
				RAYWHITE
			);
		}

		f32 offset = Global.world_w*0.3f - std::sinf(f32(GetTime())*8.0f)*6.0f;
		Draw::text_centered(
			Font_ID::Averia_Sans_Libre_Bold,
			">",
			{x - offset, y + PAUSED_FONT_SIZE*f32(m_paused_index)},
			PAUSED_FONT_SIZE,
			COL_YELLOW
		);
		Draw::text_centered(
			Font_ID::Averia_Sans_Libre_Bold,
			"<",
			{x + offset, y + PAUSED_FONT_SIZE*f32(m_paused_index)},
			PAUSED_FONT_SIZE,
			COL_YELLOW
		);
	}
}
