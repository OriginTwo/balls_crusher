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
	i32 m_menu_index = 0;
};
