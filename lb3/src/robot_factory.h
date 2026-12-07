#ifndef ROBOT_FACTORY_H_
#define ROBOT_FACTORY_H_

#include <memory>
#include <random>
#include <vector>

#include "ability_factory.h"
#include "field.h"
#include "position.h"
#include "robot.h"
#include "robot_registry.h"

class RobotFactory {
public:
	RobotFactory(const Position& top_left, int spawn_period, int spawn_limit);

	bool Occupies(const Position& position) const;
	int remaining_spawns() const;
	bool IsExhausted() const;
	void SetEnemyRank(int rank) { enemy_rank_ = rank; }

	std::shared_ptr<Robot> CreateEnemy();
	void PassTurn(const Field& field, RobotRegistry& registry);

private:
	friend class SaveStorage;

	std::vector<Position> FreeNeighbours(const Field& field,
			const RobotRegistry& registry) const;

	Position top_left_;
	int spawn_period_;
	int remaining_spawns_;
	int turns_since_spawn_;
	int enemy_rank_ = 1;
	AbilityFactory ability_factory_;
	std::mt19937 random_engine_;
};

#endif
