#ifndef ROBOT_REGISTRY_H_
#define ROBOT_REGISTRY_H_

#include <cstddef>
#include <memory>
#include <vector>

#include "game_types.h"
#include "position.h"
#include "robot.h"

class RobotRegistry {
public:
	void Add(std::shared_ptr<Robot> robot, const Position& position);

	std::shared_ptr<Robot> FindAt(const Position& position) const;
	bool IsOccupied(const Position& position) const;
	Position PositionOf(const std::shared_ptr<Robot>& robot) const;
	void MoveTo(const std::shared_ptr<Robot>& robot, const Position& position);
	void RemoveDestroyed();

	std::vector<std::shared_ptr<Robot>> AllRobots() const;
	std::vector<std::shared_ptr<Robot>> RobotsOfFaction(Faction faction) const;

private:
	struct PlacedRobot {
		std::shared_ptr<Robot> robot;
		Position position;
	};

	std::size_t IndexOf(const std::shared_ptr<Robot>& robot) const;

	std::vector<PlacedRobot> placed_robots_;
};

#endif
