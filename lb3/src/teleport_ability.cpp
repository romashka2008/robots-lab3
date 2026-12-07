#include "teleport_ability.h"

#include <algorithm>

#include "movement_system.h"
#include "position.h"
#include "robot.h"
#include "robot_registry.h"

namespace {

const int kInitialEnergyCost = 5;
const int kRange = 5;

}

TeleportAbility::TeleportAbility() : energy_cost_(kInitialEnergyCost) {}

AbilityType TeleportAbility::type() const {
	return AbilityType::kTeleport;
}

int TeleportAbility::energy_cost() const {
	return energy_cost_;
}

int TeleportAbility::power() const {
	return kRange;
}

bool TeleportAbility::Apply(const std::shared_ptr<Robot>& user, const Position& target,
		RobotRegistry& registry, MovementSystem& movement_system) {
	if (registry.PositionOf(user).RangeTo(target) > kRange) {
		return false;
	}
	return movement_system.TeleportTo(user, target);
}

void TeleportAbility::Upgrade() {
	energy_cost_ = std::max(1, energy_cost_ - 1);
}
