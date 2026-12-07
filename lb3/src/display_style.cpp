#include "display_style.h"

#include <fstream>

DisplayStyle::DisplayStyle() {
	for (auto& row : symbols_) {
		row = {{'.', '#', 'P', 'E', 'F', '~'}};
	}
	colors_[kEnemies][kEnemyTile] = 31;
	colors_[kWalls][kWallTile] = 33;
	colors_[kWalls][kFactoryTile] = 33;
	colors_[kStatuses][kStatusTile] = 36;
}

void DisplayStyle::Load(const std::string& path) {
	std::ifstream file(path);
	DisplayStyle candidate;
	const char* names[] = {"standard", "enemies", "walls", "statuses"};
	loaded_ = false;
	for (int mode = 0; mode < kModeCount; ++mode) {
		std::string name;
		if (!(file >> name) || name != names[mode]) {
			return;
		}
		for (int tile = 0; tile < kTileCount; ++tile) {
			std::string symbol;
			int color = 0;
			if (!(file >> symbol >> color) || symbol.size() != 1 ||
					(color != 0 && (color < 30 || color > 37))) {
				return;
			}
			candidate.symbols_[mode][tile] = symbol[0];
			candidate.colors_[mode][tile] = color;
		}
	}
	std::string extra;
	if (!(file >> extra) && file.eof()) {
		*this = candidate;
	}
}
