#pragma once

#include "core/define.h"
#include "core/scene.h"

struct Global_State {
	bool app_running = true;

	f32 world_w;
	f32 world_h;

	Scene *scene;

	u32 score;
};

extern Global_State Global;
