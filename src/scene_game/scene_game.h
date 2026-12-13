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
	enum class State {
		Normal,
		Paused,
		Game_Over,
	};

	State m_state = State::Normal;

	Buffered_Input m_input;
	Crusher m_crusher;
	Ball_Manager m_ball_man;
	f32 m_score_text_anim_scale = 0.0f;

	f32 m_shake_timer = 0.0f;
	f32 m_shake_strength = 0.0f;
	Vector2 m_shake_offset{};

	i32 m_paused_index = 0;
	bool m_paused_going_to_normal = false;
	f32 m_paused_to_normal_timer = 0.0f;

	f32 m_game_over_timer = 1.0f;

private:
	void normal_tick(f32 dt);
	void paused_tick(f32 dt);
	void game_over_tick(f32 dt);

	void paused_draw();
};
