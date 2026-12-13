#pragma once

#include <vector>

#include <raylib.h>

#include "define.h"
#include "asset.h"

class Audio {
public:
	static void init();
	static void deinit();
	static void tick();

	static void play_sound(Sound_ID id);

	// return true if volume changed
	static bool increase_master_volume();
	static bool decrease_master_volume();
	static bool increase_effects_volume();
	static bool decrease_effects_volume();
	static bool increase_music_volume();
	static bool decrease_music_volume();

	inline static i32 get_master_volume() {return s_master_volume;}
	inline static i32 get_effects_volume() {return s_effects_volume;}
	inline static i32 get_music_volume() {return s_music_volume;}

private:
	inline static i32 s_master_volume = 100;
	inline static i32 s_effects_volume = 100;
	inline static i32 s_music_volume = 100;

	inline static std::vector<Sound> s_sounds;
};
