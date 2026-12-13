#include <vector>

#include <raylib.h>

#include "audio.h"
#include "asset.h"

void Audio::init(i32 master, i32 effects, i32 music) {
	s_master_volume = master;
	s_effects_volume = effects;
	s_music_volume = music;

	SetMasterVolume(f32(s_master_volume)/100.0f);
}

void Audio::deinit() {
	for (Sound &instance : s_sounds) {
		UnloadSoundAlias(instance);
	}
}

void Audio::tick() {
	for (std::size_t i = 0; i < s_sounds.size(); i++) {
		if (!IsSoundPlaying(s_sounds[i])) {
			UnloadSoundAlias(s_sounds[i]);
			s_sounds[i] = s_sounds.back();
			s_sounds.pop_back();
		}
	}

	if (IsMusicStreamPlaying(s_music.first)) {
		SetMusicVolume(s_music.first, f32(s_music_volume)/100.0f*s_music.second);
		UpdateMusicStream(s_music.first);
	}
}

void Audio::play_sound(Sound_ID id) {
	auto [source, base_volume] = Asset::get_sound(id);
	Sound instance = LoadSoundAlias(source);
	SetSoundVolume(instance, f32(s_effects_volume)/100.0f*base_volume);
	PlaySound(instance);
	s_sounds.push_back(instance);
}

void Audio::play_music(Music_ID id) {
	s_music = Asset::get_music(id);
	PlayMusicStream(s_music.first);
}

bool Audio::set_master_volume(i32 new_volume) {
	if (new_volume != s_master_volume && 0 <= new_volume && new_volume <= 100) {
		s_master_volume = new_volume;
		SetMasterVolume(f32(s_master_volume)/100.0f);
		return true;
	}
	return false;
}

bool Audio::set_effects_volume(i32 new_volume) {
	if (new_volume != s_effects_volume && 0 <= new_volume && new_volume <= 100) {
		s_effects_volume = new_volume;
		return true;
	}
	return false;
}

bool Audio::set_music_volume(i32 new_volume) {
	if (new_volume != s_music_volume && 0 <= new_volume && new_volume <= 100) {
		s_music_volume = new_volume;
		return true;
	}
	return false;
}
