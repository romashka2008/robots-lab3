#ifndef SPLASH_STRIKE_ABILITY_H_
#define SPLASH_STRIKE_ABILITY_H_

#include "ability.h"

class SplashStrikeAbility : public Ability {
public:
	SplashStrikeAbility();

	AbilityType type() const override;
	int energy_cost() const override;
	int power() const override;
	bool Apply(const std::shared_ptr<Robot>& user, const Position& target,
			RobotRegistry& registry, MovementSystem& movement_system) override;
	void Upgrade() override;

private:
	int radius_;
};

#endif
