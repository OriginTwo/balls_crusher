#pragma once

#include "core/define.h"
#include "core/scene.h"

constexpr const char *SAVE_FILE_PATH = "data.dat";

struct Save_Data {
	i32 window_size_index = -1;
	i32 master_volume = 100;
	i32 effects_volume = 100;
	i32 music_volume = 100;
	u32 high_score = 0;
	u32 last_score = 0;
};

struct Global_State {
	bool app_running = true;

	f32 world_w;
	f32 world_h;

	u32 score;

	Scene *scene;
	Save_Data save;

	void load_save();
	void write_save();
};

extern Global_State Global;
