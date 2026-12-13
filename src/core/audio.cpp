#include <vector>

#include <raylib.h>

#include "audio.h"
#include "asset.h"

void Audio::init() {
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
}

void Audio::play_sound(Sound_ID id) {
	auto [source, base_volume] = Asset::get_sound(id);
	Sound instance = LoadSoundAlias(source);
	SetSoundVolume(instance, f32(s_effects_volume)/100.0f*base_volume);
	PlaySound(instance);
	s_sounds.push_back(instance);
}

bool Audio::increase_master_volume() {
	if (s_master_volume < 100) {
		s_master_volume += 5;
		SetMasterVolume(f32(s_master_volume)/100.0f);
		return true;
	}
	return false;
}

bool Audio::decrease_master_volume() {
	if (s_master_volume > 0) {
		s_master_volume -= 5;
		SetMasterVolume(f32(s_master_volume)/100.0f);
		return true;
	}
	return false;
}

bool Audio::increase_effects_volume() {
	if (s_effects_volume < 100) {
		s_effects_volume += 5;
		return true;
	}
	return false;
}

bool Audio::decrease_effects_volume() {
	if (s_effects_volume > 0) {
		s_effects_volume -= 5;
		return true;
	}
	return false;
}

bool Audio::increase_music_volume() {
	if (s_music_volume < 100) {
		s_music_volume += 5;
		return true;
	}
	return false;
}

bool Audio::decrease_music_volume() {
	if (s_music_volume > 0) {
		s_music_volume -= 5;
		return true;
	}
	return false;
}
