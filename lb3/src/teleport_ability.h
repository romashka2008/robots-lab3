#ifndef TELEPORT_ABILITY_H_
#define TELEPORT_ABILITY_H_

#include "ability.h"

class TeleportAbility : public Ability {
public:
	TeleportAbility();

	AbilityType type() const override;
	int energy_cost() const override;
	int power() const override;
	bool Apply(const std::shared_ptr<Robot>& user, const Position& target,
			RobotRegistry& registry, MovementSystem& movement_system) override;
	void Upgrade() override;

private:
	int energy_cost_;
};

#endif
