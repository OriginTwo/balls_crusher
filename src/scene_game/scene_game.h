#pragma once

#include <raylib.h>

#include "../core/core.h"
#include "input.h"
#include "crusher.h"
#include "ball.h"

class Scene_Game : public Scene {
public:
	Scene_Game();
	~Scene_Game() override;

	void tick(f32 dt) override;
	void draw() override;

private:
	Buffered_Input m_input;
	Crusher m_crusher;
	Ball_Manager m_ball_man;
	f32 m_score_text_anim_scale = 0.0f;
	bool m_game_over = false;
	f32 m_game_over_timer = 1.0f;

	void normal_tick(f32 dt);
	void game_over_tick(f32 dt);
};
