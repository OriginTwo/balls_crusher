#pragma once

#include <raylib.h>

#include "../core/core.h"
#include "crusher.h"
#include "ball.h"

class Scene_Game : public Scene {
public:
	Scene_Game();
	~Scene_Game() override;

	void tick(f32 dt) override;
	void draw() override;
	void rescaled(f32 new_scale) override;

private:
	Crusher m_crusher;
	Ball_Manager m_ball_man;
	Camera2D m_cam{};
	f32 m_score_text_anim_scale = 0.0f;
};
