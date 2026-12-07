#ifndef LONG_STRIKE_ABILITY_H_
#define LONG_STRIKE_ABILITY_H_

#include "ability.h"

class LongStrikeAbility : public Ability {
public:
	LongStrikeAbility();

	AbilityType type() const override;
	int energy_cost() const override;
	int power() const override;
	bool Apply(const std::shared_ptr<Robot>& user, const Position& target,
			RobotRegistry& registry, MovementSystem& movement_system) override;
	void Upgrade() override;

private:
	int damage_percent_;
};

#endif
