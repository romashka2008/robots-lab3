#ifndef ABILITY_SET_H_
#define ABILITY_SET_H_

#include <memory>
#include <vector>

#include "ability.h"
#include "game_types.h"

class AbilitySet {
public:
	void Add(std::unique_ptr<Ability> ability);
	bool Has(AbilityType type) const;
	Ability& Get(AbilityType type) const;

	const std::vector<std::unique_ptr<Ability>>& abilities() const;

private:
	std::vector<std::unique_ptr<Ability>> abilities_;
};

#endif
