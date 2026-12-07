#include "ability_factory.h"

#include "splash_strike_ability.h"
#include "heal_ability.h"
#include "long_strike_ability.h"
#include "teleport_ability.h"

std::unique_ptr<Ability> AbilityFactory::Create(AbilityType type) const {
	switch (type) {
		case AbilityType::kSplashStrike:
			return std::make_unique<SplashStrikeAbility>();
		case AbilityType::kLongStrike:
			return std::make_unique<LongStrikeAbility>();
		case AbilityType::kHeal:
			return std::make_unique<HealAbility>();
		case AbilityType::kTeleport:
			return std::make_unique<TeleportAbility>();
	}
	return std::make_unique<HealAbility>();
}
