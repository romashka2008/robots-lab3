#ifndef LEVEL_STATE_H_
#define LEVEL_STATE_H_

#include "ability_system.h"
#include "cell_status_system.h"
#include "enemy_controller.h"
#include "field.h"
#include "robot_factory.h"

class LevelState {
public:
	LevelState(int width, int height)
			: field(width, height), cell_statuses(field),
			movement(field, robots, cell_statuses),
			abilities(robots, movement),
			enemies(field, robots, movement, abilities) {}

	LevelState(const LevelState&) = delete;
	LevelState& operator=(const LevelState&) = delete;

	Field field;
	RobotRegistry robots;
	CellStatusSystem cell_statuses;
	MovementSystem movement;
	AbilitySystem abilities;
	EnemyController enemies;
	std::unique_ptr<RobotFactory> factory;
};

#endif
