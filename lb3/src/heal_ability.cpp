#include "heal_ability.h"

#include <memory>

#include "robot.h"
#include "shield_status.h"

namespace {

const int kEnergyCost = 5;
const int kInitialAmount = 15;
const int kUpgradePercent = 20;

}

HealAbility::HealAbility() : amount_(kInitialAmount) {}

AbilityType HealAbility::type() const {
	return AbilityType::kHeal;
}

int HealAbility::energy_cost() const {
	return kEnergyCost;
}

int HealAbility::power() const {
	return amount_;
}

bool HealAbility::Apply(const std::shared_ptr<Robot>& user, const Position&, RobotRegistry&,
		MovementSystem&) {
	int overflow = user->health() + amount_ - user->max_health();
	user->Heal(amount_);
	if (overflow > 0) {
		user->statuses().Add(std::make_unique<ShieldStatus>(overflow));
	}
	return true;
}

void HealAbility::Upgrade() {
	amount_ += kInitialAmount * kUpgradePercent / 100;
}
