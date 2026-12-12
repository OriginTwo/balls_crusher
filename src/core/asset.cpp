#include <raylib.h>

#include "define.h"
#include "asset.h"

namespace {
	#include "generated_asset_data.h"

	Sound load_sound_from_memory(const char *data, int size) {
		Wave wave = LoadWaveFromMemory(".ogg", (const u8 *)data, size);
		return LoadSoundFromWave(wave);
	}
}

void Asset::load() {
	// texture

	// sound
	s_sounds[std::size_t(Sound_ID::Ball_Crushed_1)] = load_sound_from_memory(Sound_Ball_Crushed_1, Sound_Ball_Crushed_1_size);
	s_sounds[std::size_t(Sound_ID::Ball_Crushed_2)] = load_sound_from_memory(Sound_Ball_Crushed_2, Sound_Ball_Crushed_2_size);
	s_sounds[std::size_t(Sound_ID::Ball_Crushed_3)] = load_sound_from_memory(Sound_Ball_Crushed_3, Sound_Ball_Crushed_3_size);
	s_sounds[std::size_t(Sound_ID::Ball_Crushed_4)] = load_sound_from_memory(Sound_Ball_Crushed_4, Sound_Ball_Crushed_4_size);
	s_sounds[std::size_t(Sound_ID::Crusher_Impact)] = load_sound_from_memory(Sound_Crusher_Impact, Sound_Crusher_Impact_size);

	// music

	// font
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
