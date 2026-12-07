#ifndef ABILITY_FACTORY_H_
#define ABILITY_FACTORY_H_

#include <memory>

#include "ability.h"
#include "game_types.h"

class AbilityFactory {
public:
	std::unique_ptr<Ability> Create(AbilityType type) const;
};

#endif
