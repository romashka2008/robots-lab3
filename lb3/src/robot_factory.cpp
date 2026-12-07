#include "robot_factory.h"

#include <algorithm>

namespace {

const int kFactorySize = 2;

}

RobotFactory::RobotFactory(const Position& top_left, int spawn_period, int spawn_limit)
		: top_left_(top_left),
			spawn_period_(std::max(1, spawn_period)),
			remaining_spawns_(std::max(0, spawn_limit)),
			turns_since_spawn_(0),
			random_engine_(std::random_device{}()) {}

bool RobotFactory::Occupies(const Position& position) const {
	return position.x() >= top_left_.x() && position.x() < top_left_.x() + kFactorySize &&
			position.y() >= top_left_.y() && position.y() < top_left_.y() + kFactorySize;
}

int RobotFactory::remaining_spawns() const {
	return remaining_spawns_;
}

bool RobotFactory::IsExhausted() const {
	return remaining_spawns_ == 0;
}

std::shared_ptr<Robot> RobotFactory::CreateEnemy() {
	std::shared_ptr<Robot> enemy = std::make_shared<Robot>(Faction::kEnemy, 40, 8, 15, 10, 2);
	std::uniform_int_distribution<int> coin(0, 1);
	AbilityType ability = coin(random_engine_) == 0 ? AbilityType::kHeal : AbilityType::kTeleport;
	enemy->SetInitialRank(enemy_rank_);
	enemy->abilities().Add(ability_factory_.Create(ability));
	return enemy;
}

void RobotFactory::PassTurn(const Field& field, RobotRegistry& registry) {
	if (IsExhausted()) {
		return;
	}
	++turns_since_spawn_;
	if (turns_since_spawn_ < spawn_period_) {
		return;
	}
	std::vector<Position> free_cells = FreeNeighbours(field, registry);
	if (free_cells.empty()) {
		return;
	}
	registry.Add(CreateEnemy(), free_cells.front());
	turns_since_spawn_ = 0;
	--remaining_spawns_;
}

std::vector<Position> RobotFactory::FreeNeighbours(const Field& field,
		const RobotRegistry& registry) const {
	std::vector<Position> free_cells;
	for (int y = top_left_.y() - 1; y <= top_left_.y() + kFactorySize; ++y) {
		for (int x = top_left_.x() - 1; x <= top_left_.x() + kFactorySize; ++x) {
			Position position(x, y);
			if (field.IsPassable(position) && !registry.IsOccupied(position)) {
				free_cells.push_back(position);
			}
		}
	}
	return free_cells;
}
