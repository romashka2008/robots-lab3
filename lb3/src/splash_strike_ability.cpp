#include "splash_strike_ability.h"

#include <memory>

#include "overload_status.h"
#include "position.h"
#include "robot.h"
#include "robot_registry.h"

namespace {

const int kEnergyCost = 5;
const int kInitialRadius = 1;

}

SplashStrikeAbility::SplashStrikeAbility() : radius_(kInitialRadius) {}

AbilityType SplashStrikeAbility::type() const {
	return AbilityType::kSplashStrike;
}

int SplashStrikeAbility::energy_cost() const {
	return kEnergyCost;
}

int SplashStrikeAbility::power() const {
	return radius_;
}

bool SplashStrikeAbility::Apply(const std::shared_ptr<Robot>& user, const Position&,
		RobotRegistry& registry, MovementSystem&) {
	Position user_position = registry.PositionOf(user);
	bool is_anyone_hit = false;
	for (const std::shared_ptr<Robot>& robot : registry.AllRobots()) {
		bool is_near = registry.PositionOf(robot).RangeTo(user_position) <= radius_;
		if (is_near && !robot->IsAllyOf(*user)) {
			user->DealDamage(*robot, user->attack());
			robot->statuses().Add(std::make_unique<OverloadStatus>());
			is_anyone_hit = true;
		}
	}
	return is_anyone_hit;
}

void SplashStrikeAbility::Upgrade() {
	++radius_;
}
