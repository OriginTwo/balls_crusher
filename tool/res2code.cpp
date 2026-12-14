#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>
#include <tuple>

std::ofstream id_file;
std::ofstream data_file;

std::vector<std::pair<std::string, std::string>> id2data;

void generate(
	const std::string &name,
	const std::filesystem::path &dir,
	const std::string &ext
) {
	id2data.clear();

	std::string id_type = name + "_ID";
	id_file << "enum class " << id_type << " {\n";

	for (const auto &dir_entry : std::filesystem::directory_iterator{dir}) {
		if (dir_entry.path().extension() != ext) {
			continue;
		}

		std::string id_name = dir_entry.path().stem().string();
		id_name[0] = std::toupper(id_name[0]);
		for (size_t i = 1; i < id_name.size(); i++) {
			if (id_name[i - 1] == '_') {
				id_name[i] = std::toupper(id_name[i]);
			}
		}
		id_file << '\t' << id_name << ",\n";

		std::ifstream file(dir_entry.path(), std::ios::binary);
		file.seekg(0, std::ios::end);
		size_t file_size = file.tellg();
		file.seekg(0, std::ios::beg);
		std::string file_data(file_size, 0);
		file.read(file_data.data(), file_size);
		file.close();

		std::string data_name = name + '_' + id_name;
		data_file << "constexpr int " << data_name << "_size = " << file_size << ";\n";
		data_file << "const char " << data_name << "[] = {";
		for (size_t i = 0; i < file_data.size(); i++) {
			if (i > 0) data_file << ',';
			data_file << int(file_data[i]);
		}
		data_file << "};\n";

		id2data.emplace_back(id_name, data_name);
	}

	id_file << "\tCOUNT,\n";
	id_file << "};\n";
}

int main() {
	id_file = std::ofstream("src/core/generated_asset_ids.h");
	data_file = std::ofstream("src/core/generated_asset_data.h");

	generate("Image", "build/res/image", ".png");
	generate("Texture", "build/res/texture", ".png");
	generate("Font", "build/res/font", ".ttf");
	generate("Sound", "build/res/sound", ".ogg");
	generate("Music", "build/res/music", ".ogg");

	id_file.close();
	data_file.close();
}
