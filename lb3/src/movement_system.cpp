#include "movement_system.h"

namespace {

const int kMoveEnergyCost = 1;

}

MovementSystem::MovementSystem(const Field& field, RobotRegistry& registry,
		CellStatusSystem& cell_status_system)
		: field_(field), registry_(registry), cell_status_system_(cell_status_system) {}

bool MovementSystem::TryMove(const std::shared_ptr<Robot>& robot, Direction direction) {
	if (robot->statuses().IsMovementBlocked()) {
		return false;
	}
	Position target = registry_.PositionOf(robot).Shifted(direction);
	if (!field_.IsPassable(target)) {
		return false;
	}
	std::shared_ptr<Robot> other_robot = registry_.FindAt(target);
	if (other_robot != nullptr) {
		return robot->InteractWith(*other_robot);
	}
	if (!robot->TrySpendEnergy(kMoveEnergyCost)) {
		return false;
	}
	registry_.MoveTo(robot, target);
	cell_status_system_.ApplyTo(*robot, target);
	return true;
}

bool MovementSystem::TeleportTo(const std::shared_ptr<Robot>& robot, const Position& target) {
	if (!field_.IsPassable(target) || registry_.IsOccupied(target)) {
		return false;
	}
	registry_.MoveTo(robot, target);
	cell_status_system_.ApplyTo(*robot, target);
	return true;
}
