#include "long_strike_ability.h"

#include <memory>

#include "burn_status.h"
#include "position.h"
#include "robot.h"
#include "robot_registry.h"

namespace {

const int kEnergyCost = 5;
const int kRange = 3;
const int kInitialDamagePercent = 100;
const int kUpgradePercent = 20;
const int kBurnTurns = 3;

}

LongStrikeAbility::LongStrikeAbility() : damage_percent_(kInitialDamagePercent) {}

AbilityType LongStrikeAbility::type() const {
	return AbilityType::kLongStrike;
}

int LongStrikeAbility::energy_cost() const {
	return kEnergyCost;
}

int LongStrikeAbility::power() const {
	return damage_percent_;
}

bool LongStrikeAbility::Apply(const std::shared_ptr<Robot>& user, const Position& target,
		RobotRegistry& registry, MovementSystem&) {
	std::shared_ptr<Robot> victim = registry.FindAt(target);
	if (victim == nullptr || victim->IsAllyOf(*user)) {
		return false;
	}
	if (registry.PositionOf(user).RangeTo(target) > kRange) {
		return false;
	}
	user->DealDamage(*victim, user->attack() * damage_percent_ / 100);
	victim->statuses().Add(std::make_unique<BurnStatus>(kBurnTurns));
	return true;
}

void LongStrikeAbility::Upgrade() {
	damage_percent_ += kUpgradePercent;
}
