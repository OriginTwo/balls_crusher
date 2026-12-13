#include "../core/core.h"
#include "scene.h"

Scene_Game::Scene_Game() : m_ball_man(m_crusher) {
	m_cam.zoom = 1.0f;
}

Scene_Game::~Scene_Game() {
}

void Scene_Game::tick(f32 dt) {
	m_crusher.tick(dt);
	m_ball_man.tick(dt);
}

void Scene_Game::draw() {
	BeginMode2D(m_cam);
	m_crusher.draw();
	m_ball_man.draw();
	EndMode2D();
}

void Scene_Game::rescaled(f32 new_scale) {
	m_cam.zoom = new_scale;
}
