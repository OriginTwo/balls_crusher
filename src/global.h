#pragma once

#include "core/define.h"
#include "core/scene.h"

constexpr const char *SAVE_FILE_PATH = "data.dat";

struct Save_Data {
	i32 window_size_index;
	i32 master_volume;
	i32 effects_volume;
	i32 music_volume;
	u32 high_score;
	u32 last_score;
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
