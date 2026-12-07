#ifndef ABILITY_H_
#define ABILITY_H_

#include <memory>

#include "game_types.h"

class MovementSystem;
class Position;
class Robot;
class RobotRegistry;

class Ability {
public:
	virtual ~Ability() = default;

	virtual AbilityType type() const = 0;
	virtual int energy_cost() const = 0;
	virtual int power() const = 0;
	virtual bool Apply(const std::shared_ptr<Robot>& user, const Position& target,
			RobotRegistry& registry, MovementSystem& movement_system) = 0;
	virtual void Upgrade() = 0;
};

#endif
