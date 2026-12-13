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
	Input::tick();

	u32 prev_score = Global.score;

	m_crusher.tick(dt);
	if (m_ball_man.tick(dt)) {
		delete Global.scene;
		Global.scene = new Scene_Menu();
	}

	m_score_text_anim_scale -= dt*5.0f;
	if (Global.score != prev_score) m_score_text_anim_scale = 1.0f;
	if (m_score_text_anim_scale <= 0.0f) m_score_text_anim_scale = 0.0f;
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
