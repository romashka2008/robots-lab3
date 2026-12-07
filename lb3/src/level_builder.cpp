#include "level_builder.h"

#include <algorithm>
#include <stdexcept>
#include <vector>

namespace {

const int kWallPercent = 10;
const int kCellsPerEnemy = 40;
const int kMinEnemyDistanceFromPlayer = 5;
const int kFactorySpawnPeriod = 5;
const int kFactorySpawnLimit = 3;
const int kNoStatusPercent = 80;
const int kOneStatusPercent = 15;
const int kStatusTypeCount = 4;

}

LevelBuilder::LevelBuilder() : random_engine_(std::random_device{}()) {}

std::unique_ptr<RobotFactory> LevelBuilder::Build(Field& field, RobotRegistry& registry,
		const std::shared_ptr<Robot>& player, int number, int rank_bonus) {
	std::unique_ptr<RobotFactory> factory = PlaceFactory(field);
	PlaceWalls(field);
	PlaceCellStatuses(field, number);
	Position player_position = RandomFreePosition(field, registry);
	registry.Add(player, player_position);
	factory->SetEnemyRank(std::min(number, 40) + rank_bonus);
	PlaceEnemies(field, registry, *factory, player_position);
	return factory;
}

void LevelBuilder::PlaceWalls(Field& field) {
	int wall_count = field.width() * field.height() * kWallPercent / 100;
	std::vector<Position> candidates;
	for (int y = 0; y < field.height(); ++y) {
		for (int x = 0; x < field.width(); ++x) {
			Position position(x, y);
			if (field.IsPassable(position)) {
				candidates.push_back(position);
			}
		}
	}
	std::shuffle(candidates.begin(), candidates.end(), random_engine_);
	for (const Position& position : candidates) {
		field.SetPassable(position, false);
		if (!IsConnected(field)) {
			field.SetPassable(position, true);
		} else if (--wall_count == 0) {
			break;
		}
	}
}

bool LevelBuilder::IsConnected(const Field& field) const {
	int free_count = 0;
	std::vector<Position> queue;
	std::vector<std::vector<bool>> visited(field.height(), std::vector<bool>(field.width()));
	for (int y = 0; y < field.height(); ++y) {
		for (int x = 0; x < field.width(); ++x) {
			if (field.IsPassable(Position(x, y))) {
				if (queue.empty()) {
					queue.emplace_back(x, y);
					visited[y][x] = true;
				}
				++free_count;
			}
		}
	}
	for (std::size_t i = 0; i < queue.size(); ++i) {
		for (Direction direction : {kUp, kDown, kLeft, kRight}) {
			Position next = queue[i].Shifted(direction);
			if (field.IsPassable(next) && !visited[next.y()][next.x()]) {
				visited[next.y()][next.x()] = true;
				queue.push_back(next);
			}
		}
	}
	return queue.size() == static_cast<std::size_t>(free_count);
}

std::unique_ptr<RobotFactory> LevelBuilder::PlaceFactory(Field& field) {
	std::uniform_int_distribution<int> x_distribution(0, field.width() - 2);
	std::uniform_int_distribution<int> y_distribution(0, field.height() - 2);
	while (true) {
		Position top_left(x_distribution(random_engine_), y_distribution(random_engine_));
		std::vector<Position> factory_cells = {
				top_left,
				top_left.Shifted(Direction::kRight),
				top_left.Shifted(Direction::kDown),
				top_left.Shifted(Direction::kDown).Shifted(Direction::kRight)};
		bool is_place_free = true;
		for (const Position& cell : factory_cells) {
			is_place_free = is_place_free && field.IsPassable(cell);
		}
		if (is_place_free) {
			for (const Position& cell : factory_cells) {
				field.SetPassable(cell, false);
			}
			return std::make_unique<RobotFactory>(
					top_left, kFactorySpawnPeriod, kFactorySpawnLimit);
		}
	}
}

void LevelBuilder::PlaceCellStatuses(Field& field, int number) {
	std::uniform_int_distribution<int> percent_distribution(0, 99);
	std::uniform_int_distribution<int> type_distribution(0, kStatusTypeCount - 1);
	for (int y = 0; y < field.height(); ++y) {
		for (int x = 0; x < field.width(); ++x) {
			Position position(x, y);
			if (!field.IsPassable(position)) {
				continue;
			}
			int roll = percent_distribution(random_engine_);
			int status_count = 2;
			if (roll < kNoStatusPercent - std::min(number - 1, 60)) {
				status_count = 0;
			} else if (roll < kNoStatusPercent + kOneStatusPercent - std::min(number - 1, 60) / 2) {
				status_count = 1;
			}
			for (int i = 0; i < status_count; ++i) {
				field.AddStatus(position, static_cast<StatusType>(type_distribution(random_engine_)));
			}
		}
	}
}

void LevelBuilder::PlaceEnemies(const Field& field, RobotRegistry& registry,
		RobotFactory& factory, const Position& player_position) {
	int enemy_count = std::max(1, field.width() * field.height() / kCellsPerEnemy);
	std::vector<Position> candidates;
	for (int y = 0; y < field.height(); ++y) {
		for (int x = 0; x < field.width(); ++x) {
			Position position(x, y);
			if (field.IsPassable(position) && !registry.IsOccupied(position) &&
					position.DistanceTo(player_position) >= kMinEnemyDistanceFromPlayer) {
				candidates.push_back(position);
			}
		}
	}
	std::shuffle(candidates.begin(), candidates.end(), random_engine_);
	int count = std::min(enemy_count, static_cast<int>(candidates.size()));
	for (int i = 0; i < count; ++i) {
		registry.Add(factory.CreateEnemy(), candidates[i]);
	}
}

Position LevelBuilder::RandomPosition(const Field& field) {
	std::uniform_int_distribution<int> x_distribution(0, field.width() - 1);
	std::uniform_int_distribution<int> y_distribution(0, field.height() - 1);
	return Position(x_distribution(random_engine_), y_distribution(random_engine_));
}

Position LevelBuilder::RandomFreePosition(const Field& field,
		const RobotRegistry& registry) {
	while (true) {
		Position position = RandomPosition(field);
		if (field.IsPassable(position) && !registry.IsOccupied(position)) {
			return position;
		}
	}
}
