#pragma once

#include "define.h"
#include "asset.h"

#include <raylib.h>

#include <vector>
#include <tuple>

class Audio {
public:
	static void init(i32 master, i32 effects, i32 musics);
	static void deinit();
	static void tick();

	static void play_sound(Sound_ID id);
	static void play_music(Music_ID id);

	// return true if volume changed
	static bool set_master_volume(i32 new_volume);
	static bool set_effects_volume(i32 new_volume);
	static bool set_music_volume(i32 new_volume);

	inline static i32 get_master_volume() {return s_master_volume;}
	inline static i32 get_effects_volume() {return s_effects_volume;}
	inline static i32 get_music_volume() {return s_music_volume;}

private:
	inline static i32 s_master_volume = 100;
	inline static i32 s_effects_volume = 100;
	inline static i32 s_music_volume = 100;

	inline static std::vector<Sound> s_sounds;
	// (music, volume)
	inline static std::pair<Music, f32> s_music;
};
