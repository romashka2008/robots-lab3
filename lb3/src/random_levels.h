#ifndef RANDOM_LEVELS_H_
#define RANDOM_LEVELS_H_

#include "level_builder.h"
#include "level_state.h"

template <int Count>
class RandomLevels {
public:
	bool HasLevel(int number) const {
		return Count == 0 || number <= Count;
	}

	std::unique_ptr<LevelState> Build(int number, const std::shared_ptr<Robot>& player, int rank_bonus) {
		auto level = std::make_unique<LevelState>(15, 12);
		level->factory = builder_.Build(level->field, level->robots, player, number, rank_bonus);
		return level;
	}

private:
	LevelBuilder builder_;
};

#endif
