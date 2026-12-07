#include "ability_set.h"

#include <stdexcept>
#include <utility>

void AbilitySet::Add(std::unique_ptr<Ability> ability) {
	if (Has(ability->type())) {
		return;
	}
	abilities_.push_back(std::move(ability));
}

bool AbilitySet::Has(AbilityType type) const {
	for (const std::unique_ptr<Ability>& ability : abilities_) {
		if (ability->type() == type) {
			return true;
		}
	}
	return false;
}

Ability& AbilitySet::Get(AbilityType type) const {
	for (const std::unique_ptr<Ability>& ability : abilities_) {
		if (ability->type() == type) {
			return *ability;
		}
	}
	throw std::invalid_argument("Ability is not learned");
}

const std::vector<std::unique_ptr<Ability>>& AbilitySet::abilities() const {
	return abilities_;
}
