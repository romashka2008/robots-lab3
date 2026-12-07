#include "robot_registry.h"

#include <stdexcept>
#include <utility>

void RobotRegistry::Add(std::shared_ptr<Robot> robot, const Position& position) {
	if (IsOccupied(position)) {
		throw std::invalid_argument("Position is already occupied");
	}
	placed_robots_.push_back(PlacedRobot{std::move(robot), position});
}

std::shared_ptr<Robot> RobotRegistry::FindAt(const Position& position) const {
	for (const PlacedRobot& placed : placed_robots_) {
		if (placed.position == position) {
			return placed.robot;
		}
	}
	return nullptr;
}

bool RobotRegistry::IsOccupied(const Position& position) const {
	return FindAt(position) != nullptr;
}

Position RobotRegistry::PositionOf(const std::shared_ptr<Robot>& robot) const {
	return placed_robots_[IndexOf(robot)].position;
}

void RobotRegistry::MoveTo(const std::shared_ptr<Robot>& robot, const Position& position) {
	if (IsOccupied(position)) {
		throw std::invalid_argument("Position is already occupied");
	}
	placed_robots_[IndexOf(robot)].position = position;
}

void RobotRegistry::RemoveDestroyed() {
	std::size_t index = 0;
	while (index < placed_robots_.size()) {
		if (placed_robots_[index].robot->IsAlive()) {
			++index;
		} else {
			placed_robots_.erase(placed_robots_.begin() + index);
		}
	}
}

std::vector<std::shared_ptr<Robot>> RobotRegistry::AllRobots() const {
	std::vector<std::shared_ptr<Robot>> robots;
	for (const PlacedRobot& placed : placed_robots_) {
		robots.push_back(placed.robot);
	}
	return robots;
}

std::vector<std::shared_ptr<Robot>> RobotRegistry::RobotsOfFaction(Faction faction) const {
	std::vector<std::shared_ptr<Robot>> robots;
	for (const std::shared_ptr<Robot>& robot : AllRobots()) {
		if (robot->faction() == faction) {
			robots.push_back(robot);
		}
	}
	return robots;
}

std::size_t RobotRegistry::IndexOf(const std::shared_ptr<Robot>& robot) const {
	for (std::size_t index = 0; index < placed_robots_.size(); ++index) {
		if (placed_robots_[index].robot == robot) {
			return index;
		}
	}
	throw std::invalid_argument("Robot is not registered");
}
