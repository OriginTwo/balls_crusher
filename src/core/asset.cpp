#include "define.h"
#include "asset.h"

namespace {
	#include "generated_asset_data.h"

	Image load_image_impl(const char *data, int size) {
		return LoadImageFromMemory(".png", (const u8 *)data, size);
	}

	Texture load_texture_impl(const char *data, int size) {
		Image img = LoadImageFromMemory(".png", (const u8 *)data, size);
		Texture tex = LoadTextureFromImage(img);
		UnloadImage(img);
		return tex;
	}

	Font load_font_impl(const char *data, int size) {
		Font font = LoadFontFromMemory(".ttf", (const u8 *)data, size, 144, nullptr, 0);
		GenTextureMipmaps(&font.texture);
		SetTextureFilter(font.texture, TEXTURE_FILTER_TRILINEAR);
		return font;
	}

	std::pair<Sound, f32> load_sound_impl(const char *data, int size) {
		Wave wave = LoadWaveFromMemory(".ogg", (const u8 *)data, size);
		return {LoadSoundFromWave(wave), 1.0f};
	}

	std::pair<Music, f32> load_music_impl(const char *data, int size) {
		return {LoadMusicStreamFromMemory(".ogg", (const u8 *)data, size), 1.0f};
	}

	#define load_asset(name, type, id_name) do {\
			s_##name##s[std::size_t(type##_ID::id_name)] = load_##name##_impl(\
				type##_##id_name,\
				type##_##id_name##_size\
			);\
		} while (0)

	#define set_sound_volume(name, vol) do {\
			s_sounds[std::size_t(Sound_ID::name)].second = vol;\
		} while (0)

	#define set_music_volume(name, vol) do {\
			s_musics[std::size_t(Music_ID::name)].second = vol;\
		} while (0)
}

void Asset::load() {
	// image
	load_asset(image, Image, Icon);

	// texture
	load_asset(texture, Texture, Splats);

	// font
	load_asset(font, Font, Averia_Sans_Libre_Regular);
	load_asset(font, Font, Averia_Sans_Libre_Italic);
	load_asset(font, Font, Averia_Sans_Libre_Bold);

	// sound
	load_asset(sound, Sound, Ui_Selected);
	load_asset(sound, Sound, Ui_Accepted);
	load_asset(sound, Sound, Save_Deleted);
	load_asset(sound, Sound, Ball_Crushed_1);
	load_asset(sound, Sound, Ball_Crushed_2);
	load_asset(sound, Sound, Ball_Crushed_3);
	load_asset(sound, Sound, Ball_Crushed_4);
	load_asset(sound, Sound, Crusher_Impact);
	load_asset(sound, Sound, Game_Over);

	set_sound_volume(Ui_Selected, 0.90f);
	set_sound_volume(Ui_Accepted, 1.30f);
	set_sound_volume(Save_Deleted, 0.50f);
	set_sound_volume(Ball_Crushed_1, 0.50f);
	set_sound_volume(Ball_Crushed_2, 0.50f);
	set_sound_volume(Ball_Crushed_3, 0.50f);
	set_sound_volume(Ball_Crushed_4, 0.50f);
	set_sound_volume(Crusher_Impact, 0.60f);
	set_sound_volume(Game_Over, 1.00f);

	// music
	load_asset(music, Music, Moonlight);

	set_music_volume(Moonlight, 0.25f);
}

void Asset::unload() {
	for (Image &img : s_images) {
		UnloadImage(img);
	}

	for (Texture &tex : s_textures) {
		UnloadTexture(tex);
	}

	for (Font &font : s_fonts) {
		UnloadFont(font);
	}

	for (auto &[sound, volume] : s_sounds) {
		UnloadSound(sound);
	}

	for (auto &[music, volume] : s_musics) {
		UnloadMusicStream(music);
	}
}

Image Asset::get_image(Image_ID id) {
	return s_images[std::size_t(id)];
}

Texture Asset::get_texture(Texture_ID id) {
	return s_textures[std::size_t(id)];
}

Font Asset::get_font(Font_ID id) {
	return s_fonts[std::size_t(id)];
}

std::pair<Sound, f32> Asset::get_sound(Sound_ID id) {
	return s_sounds[std::size_t(id)];
}

std::pair<Music, f32> Asset::get_music(Music_ID id) {
	return s_musics[std::size_t(id)];
}
