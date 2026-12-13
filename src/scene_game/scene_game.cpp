#include "../core/core.h"
#include "../global.h"
#include "scene_game.h"
#include "input.h"

#include "../scene_menu/scene_menu.h"

Scene_Game::Scene_Game() : m_ball_man(m_crusher) {
	Global.score = 0;
}

Scene_Game::~Scene_Game() {
}

void Scene_Game::tick(f32 dt) {
	if (!m_game_over) {
		normal_tick(dt);
	} else {
		game_over_tick(dt);
	}
}

void Scene_Game::draw() {
	m_crusher.draw();
	m_ball_man.draw();

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		TextFormat("%u", Global.score),
		{Global.world_w/2.0f, Global.world_h - 64.0f},
		64.0f + 64.0f*m_score_text_anim_scale,
		RAYWHITE
	);
}

void Scene_Game::normal_tick(f32 dt) {
	m_input.tick();

	u32 prev_score = Global.score;

	m_crusher.tick(dt, m_input);
	if (m_ball_man.tick(dt)) {
		Audio::play_sound(Sound_ID::Game_Over);
		m_game_over = true;
		m_input.clear();
		m_ball_man.game_over();
	}

	m_score_text_anim_scale -= dt*5.0f;
	if (Global.score != prev_score) m_score_text_anim_scale = 1.0f;
	if (m_score_text_anim_scale <= 0.0f) m_score_text_anim_scale = 0.0f;
}

void Scene_Game::game_over_tick(f32 dt) {
	m_crusher.tick(dt*2.0f, m_input);
	m_ball_man.tick(dt*8.0f);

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
