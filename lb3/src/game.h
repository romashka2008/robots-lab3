#ifndef GAME_H_
#define GAME_H_

#include "game_session.h"

template <class LevelProvider>
class Game : public GameSession {
public:
	explicit Game(int mode) : GameSession(mode) {}

protected:
	bool HasLevel(int number) const override {
		return provider_.HasLevel(number);
	}

	std::unique_ptr<LevelState> BuildLevel(int number,
			const std::shared_ptr<Robot>& player) override {
		return provider_.Build(number, player, difficulty().EnemyRankBonus());
	}

private:
	LevelProvider provider_;
};

#endif
