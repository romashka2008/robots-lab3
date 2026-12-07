#ifndef LEVEL_BUILDER_H_
#define LEVEL_BUILDER_H_

#include <memory>
#include <random>

#include "field.h"
#include "position.h"
#include "robot.h"
#include "robot_factory.h"
#include "robot_registry.h"

class LevelBuilder {
public:
	LevelBuilder();

	std::unique_ptr<RobotFactory> Build(Field& field, RobotRegistry& registry,
			const std::shared_ptr<Robot>& player, int number, int rank_bonus);

private:
	void PlaceWalls(Field& field);
	bool IsConnected(const Field& field) const;
	std::unique_ptr<RobotFactory> PlaceFactory(Field& field);
	void PlaceCellStatuses(Field& field, int number);
	void PlaceEnemies(const Field& field, RobotRegistry& registry,
			RobotFactory& factory, const Position& player_position);
	Position RandomPosition(const Field& field);
	Position RandomFreePosition(const Field& field, const RobotRegistry& registry);
	

	std::mt19937 random_engine_;
};

#endif
