#include <raylib.h>

#include "define.h"
#include "asset.h"

namespace {
	#include "generated_asset_data.h"

	Sound load_sound_impl(const char *data, int size) {
		Wave wave = LoadWaveFromMemory(".ogg", (const u8 *)data, size);
		return LoadSoundFromWave(wave);
	}

	Font load_font_impl(const char *data, int size) {
		Font font = LoadFontFromMemory(".ttf", (const u8 *)data, size, 144, nullptr, 0);
		GenTextureMipmaps(&font.texture);
		SetTextureFilter(font.texture, TEXTURE_FILTER_TRILINEAR);
		return font;
	}

	#define load_asset(name, type, id_name) do {\
			s_##name##s[std::size_t(type##_ID::id_name)] = load_##name##_impl(\
				type##_##id_name,\
				type##_##id_name##_size\
			);\
		} while (0)
}

void Asset::load() {
	// texture

	// sound
	load_asset(sound, Sound, Ball_Crushed_1);
	load_asset(sound, Sound, Ball_Crushed_2);
	load_asset(sound, Sound, Ball_Crushed_3);
	load_asset(sound, Sound, Ball_Crushed_4);
	load_asset(sound, Sound, Crusher_Impact);
	load_asset(sound, Sound, Save_Deleted);

	// music

	// font
	load_asset(font, Font, Averia_Sans_Libre_Regular);
	load_asset(font, Font, Averia_Sans_Libre_Bold);
}

void Asset::unload() {
	for (Texture &tex : s_textures) {
		UnloadTexture(tex);
	}

	for (Sound &sound : s_sounds) {
		UnloadSound(sound);
	}

	for (Music &music : s_musics) {
		UnloadMusicStream(music);
	}

	for (Font &font : s_fonts) {
		UnloadFont(font);
	}
}

Texture Asset::get_texture(Texture_ID id) {
	return s_textures[std::size_t(id)];
}

Sound Asset::get_sound(Sound_ID id) {
	return s_sounds[std::size_t(id)];
}

Music Asset::get_music(Music_ID id) {
	return s_musics[std::size_t(id)];
}

Font Asset::get_font(Font_ID id) {
	return s_fonts[std::size_t(id)];
}
