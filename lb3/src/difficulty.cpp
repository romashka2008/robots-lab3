#include "difficulty.h"

#include <algorithm>
#include <array>
#include <random>

Difficulty::Difficulty(int level) : level_(level) {
	std::array<Modifier, 4> modifiers{{kOneAbility, kRandomStatus, kKeepStatuses, kNoUpgrades}};
	std::mt19937 random_engine(std::random_device{}());
	std::shuffle(modifiers.begin(), modifiers.end(), random_engine);
	for (int i = 0; i < level_; ++i) {
		modifiers_ |= modifiers[i];
	}
}
