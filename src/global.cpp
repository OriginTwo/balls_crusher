#include <fstream>

#include "global.h"

Global_State Global;

void Global_State::load_save() {
	std::ifstream file(SAVE_FILE_PATH, std::ios::binary);
	if (!file) {
		Global.save.window_size_index = -1;
		Global.save.master_volume = 100;
		Global.save.effects_volume = 100;
		Global.save.music_volume = 100;
		Global.save.high_score = 0;
		Global.save.last_score = 0;
	} else {
		file.read((char *)&Global.save.window_size_index, sizeof(Global.save.window_size_index));
		file.read((char *)&Global.save.master_volume, sizeof(Global.save.master_volume));
		file.read((char *)&Global.save.effects_volume, sizeof(Global.save.effects_volume));
		file.read((char *)&Global.save.music_volume, sizeof(Global.save.music_volume));
		file.read((char *)&Global.save.high_score, sizeof(Global.save.high_score));
		file.read((char *)&Global.save.last_score, sizeof(Global.save.last_score));
		file.close();
	}
}

void Global_State::write_save() {
	std::ofstream file(SAVE_FILE_PATH, std::ios::binary);
	if (file) {
		file.write((char *)&Global.save.window_size_index, sizeof(Global.save.window_size_index));
		file.write((char *)&Global.save.master_volume, sizeof(Global.save.master_volume));
		file.write((char *)&Global.save.effects_volume, sizeof(Global.save.effects_volume));
		file.write((char *)&Global.save.music_volume, sizeof(Global.save.music_volume));
		file.write((char *)&Global.save.high_score, sizeof(Global.save.high_score));
		file.write((char *)&Global.save.last_score, sizeof(Global.save.last_score));
		file.close();
	}
}
