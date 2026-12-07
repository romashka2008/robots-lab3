#ifndef ABILITY_SYSTEM_H_
#define ABILITY_SYSTEM_H_

#include <memory>

#include "game_types.h"
#include "movement_system.h"
#include "position.h"
#include "robot.h"
#include "robot_registry.h"

class AbilitySystem {
public:
	AbilitySystem(RobotRegistry& registry, MovementSystem& movement_system);

	AbilityResult Use(const std::shared_ptr<Robot>& user, AbilityType type,
			const Position& target);

private:
	RobotRegistry& registry_;
	MovementSystem& movement_system_;
};

#endif
