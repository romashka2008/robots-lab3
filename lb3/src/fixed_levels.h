#ifndef FIXED_LEVELS_H_
#define FIXED_LEVELS_H_

#include "level_state.h"

class FixedLevels {
public:
	bool HasLevel(int number) const;
	std::unique_ptr<LevelState> Build(int number, const std::shared_ptr<Robot>& player, int rank_bonus) const;
};

#endif
