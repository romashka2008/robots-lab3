#include "fixed_levels.h"

#include <fstream>
#include <stdexcept>
#include <string>

bool FixedLevels::HasLevel(int number) const {
	return number <= 2;
}

std::unique_ptr<LevelState> FixedLevels::Build(int number,
		const std::shared_ptr<Robot>& player, int rank_bonus) const {
	std::ifstream map("level" + std::to_string(number) + ".txt");
	int width = 0;
	int height = 0;
	int spawn_period = 0;
	int spawn_limit = 0;
	if (!(map >> width >> height >> spawn_period >> spawn_limit) ||
			spawn_period < 1 || spawn_limit < 0) {
		throw std::runtime_error("Cannot read level file.");
	}
	auto level = std::make_unique<LevelState>(width, height);
	Position start(-1, -1);
	std::vector<Position> enemies;
	std::string row;
	for (int y = 0; y < height; ++y) {
		if (!(map >> row) || static_cast<int>(row.size()) != width) {
			throw std::runtime_error("Invalid map row.");
		}
		for (int x = 0; x < width; ++x) {
			Position position(x, y);
			switch (row[x]) {
				case '.': break;
				case '#': level->field.SetPassable(position, false); break;
				case 'P':
					if (level->field.Contains(start)) {
						throw std::runtime_error("Multiple player positions.");
					}
					start = position;
					break;
				case 'E': enemies.push_back(position); break;
				case 'S': level->field.AddStatus(position, kSlow); break;
				case 'F':
					if (level->factory || x + 1 >= width || y + 1 >= height) {
						throw std::runtime_error("Invalid factory position.");
					}
					level->factory = std::make_unique<RobotFactory>(position, spawn_period, spawn_limit);
					break;
				default: throw std::runtime_error("Unknown map symbol.");
			}
		}
	}
	if (!level->field.Contains(start) || !level->factory ||
			level->factory->Occupies(start) || enemies.empty() || (map >> row)) {
		throw std::runtime_error("Invalid level file.");
	}
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			Position position(x, y);
			if (level->factory->Occupies(position)) {
				if (!level->field.StatusesAt(position).empty()) {
					throw std::runtime_error("Factory overlaps a status cell.");
				}
				level->field.SetPassable(position, false);
			}
		}
	}
	level->factory->SetEnemyRank(1 + rank_bonus);
	level->robots.Add(player, start);
	for (const Position& position : enemies) {
		if (!level->field.IsPassable(position)) {
			throw std::runtime_error("Enemy overlaps factory.");
		}
		level->robots.Add(level->factory->CreateEnemy(), position);
	}
	return level;
}
