#include "../core/core.h"
#include "../global.h"
#include "scene.h"

Scene_Game::Scene_Game() : m_ball_man(m_crusher) {
	Global.score = 0;

	m_cam.zoom = 1.0f;
}

Scene_Game::~Scene_Game() {
}

void Scene_Game::tick(f32 dt) {
	u32 prev_score = Global.score;

	m_crusher.tick(dt);
	m_ball_man.tick(dt);

	m_score_text_anim_scale -= dt*5.0f;
	if (Global.score != prev_score) m_score_text_anim_scale = 1.0f;
	if (m_score_text_anim_scale <= 0.0f) m_score_text_anim_scale = 0.0f;
}

void Scene_Game::draw() {
	BeginMode2D(m_cam);
	m_crusher.draw();
	m_ball_man.draw();

	Draw::text_centered(
		Font_ID::Averia_Sans_Libre_Bold,
		TextFormat("%u", Global.score),
		{Global.world_w/2.0f, Global.world_h - 64.0f},
		64.0f + 64.0f*m_score_text_anim_scale,
		RAYWHITE
	);

	DrawTextEx(Asset::get_font(Font_ID::Averia_Sans_Libre_Regular), "Start Game", {40.0f, 40.0f}, 64.0f, 0.0, RAYWHITE);
	DrawTextEx(Asset::get_font(Font_ID::Averia_Sans_Libre_Regular), "Settings", {40.0f, 104.0f}, 64.0f, 0.0, RAYWHITE);
	DrawTextEx(Asset::get_font(Font_ID::Averia_Sans_Libre_Regular), "Quit", {40.0f, 168.0f}, 64.0f, 0.0, RAYWHITE);
	EndMode2D();
}

void Scene_Game::rescaled(f32 new_scale) {
	m_cam.zoom = new_scale;
}
