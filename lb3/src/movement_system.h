#ifndef MOVEMENT_SYSTEM_H_
#define MOVEMENT_SYSTEM_H_

#include <memory>

#include "cell_status_system.h"
#include "field.h"
#include "game_types.h"
#include "position.h"
#include "robot.h"
#include "robot_registry.h"

class MovementSystem {
public:
	MovementSystem(const Field& field, RobotRegistry& registry,
			CellStatusSystem& cell_status_system);

	bool TryMove(const std::shared_ptr<Robot>& robot, Direction direction);
	bool TeleportTo(const std::shared_ptr<Robot>& robot, const Position& target);

private:
	const Field& field_;
	RobotRegistry& registry_;
	CellStatusSystem& cell_status_system_;
};

#endif
