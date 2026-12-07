#include "ability_system.h"

AbilitySystem::AbilitySystem(RobotRegistry& registry, MovementSystem& movement_system)
		: registry_(registry), movement_system_(movement_system) {}

AbilityResult AbilitySystem::Use(const std::shared_ptr<Robot>& user, AbilityType type,
		const Position& target) {
	if (!user->abilities().Has(type)) {
		return AbilityResult::kNotLearned;
	}
	if (!user->statuses().TryUseAbility()) {
		return AbilityResult::kOverloaded;
	}
	Ability& ability = user->abilities().Get(type);
	if (user->energy() < ability.energy_cost()) {
		return AbilityResult::kNoEnergy;
	}
	if (!ability.Apply(user, target, registry_, movement_system_)) {
		return AbilityResult::kInvalidTarget;
	}
	user->TrySpendEnergy(ability.energy_cost());
	return AbilityResult::kSuccess;
}
