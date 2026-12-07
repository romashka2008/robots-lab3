#ifndef DISPLAY_STYLE_H_
#define DISPLAY_STYLE_H_

#include <array>
#include <string>

class DisplayStyle {
public:
	enum Mode { kStandard, kEnemies, kWalls, kStatuses, kModeCount };
	enum Tile { kEmptyTile, kWallTile, kPlayerTile, kEnemyTile,
		kFactoryTile, kStatusTile, kTileCount };

	DisplayStyle();
	char Symbol(Mode mode, Tile tile) const { return symbols_[mode][tile]; }
	int Color(Mode mode, Tile tile) const { return colors_[mode][tile]; }
	bool loaded() const { return loaded_; }

protected:
	void Load(const std::string& path);

private:
	std::array<std::array<char, kTileCount>, kModeCount> symbols_;
	std::array<std::array<int, kTileCount>, kModeCount> colors_{};
	bool loaded_ = true;
};

#endif
