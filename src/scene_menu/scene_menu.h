#pragma once

#include <raylib.h>

#include "../core/core.h"

class Scene_Menu : public Scene {
public:
	Scene_Menu();
	~Scene_Menu() override;

	void tick(f32 dt) override;
	void draw() override;

private:
	enum class State {
		Menu,
		Options,
	};

	State m_state = State::Menu;
	i32 m_menu_index = 0;
	i32 m_option_index = 0;
	f32 m_delete_save_timer = 0.0f;
	f32 m_delete_save_cooldown = 0.0f;

private:
	void state_menu_tick(f32 dt);
	void state_menu_draw();

	void state_options_tick(f32 dt);
	void state_options_draw();
};
