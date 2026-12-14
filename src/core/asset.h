#pragma once

#include "generated_asset_ids.h"

#include <raylib.h>

#include <array>
#include <tuple>

class Asset {
public:
	Asset() = delete;

	static void load();
	static void unload();

	static Image get_image(Image_ID id);
	static Texture get_texture(Texture_ID id);
	static Font get_font(Font_ID id);
	static std::pair<Sound, f32> get_sound(Sound_ID id);
	static std::pair<Music, f32> get_music(Music_ID id);

private:
	inline static std::array<Image, std::size_t(Image_ID::COUNT)> s_images;
	inline static std::array<Texture, std::size_t(Texture_ID::COUNT)> s_textures;
	inline static std::array<Font, std::size_t(Font_ID::COUNT)> s_fonts;
	// (sound, base_volume)
	inline static std::array<std::pair<Sound, f32>, std::size_t(Sound_ID::COUNT)> s_sounds;
	inline static std::array<std::pair<Music, f32>, std::size_t(Music_ID::COUNT)> s_musics;
};
