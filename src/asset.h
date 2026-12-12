#pragma once

#include <array>

#include <raylib.h>

#include "generated_asset_ids.h"

class Asset {
public:
	Asset() = delete;

	static void load();
	static void unload();

	static Texture get_texture(Texture_ID id);
	static Sound get_sound(Sound_ID id);
	static Music get_music(Music_ID id);
	static Font get_font(Font_ID id);

private:
	inline static std::array<Texture, std::size_t(Texture_ID::COUNT)> s_textures;
	inline static std::array<Sound, std::size_t(Sound_ID::COUNT)> s_sounds;
	inline static std::array<Music, std::size_t(Music_ID::COUNT)> s_musics;
	inline static std::array<Font, std::size_t(Font_ID::COUNT)> s_fonts;
};
