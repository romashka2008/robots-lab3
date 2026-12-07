#ifndef GAME_SESSION_H_
#define GAME_SESSION_H_

#include "difficulty.h"
#include "level_state.h"
#include "player_command.h"

class GameSession {
public:
	explicit GameSession(int mode);
	virtual ~GameSession() = default;

	void Start(int difficulty = 0);
	bool ChooseAbility(AbilityType type);
	bool Act(const PlayerCommand& command);
	AbilityResult UseAbility(const PlayerCommand& command);

	const LevelState& level() const { return *level_; }
	const Robot& player() const { return *player_; }
	int level_number() const { return level_number_; }
	bool NeedsAbility() const;
	const Difficulty& difficulty() const { return difficulty_; }
	bool Won() const { return won_; }
	bool Lost() const { return !player_->IsAlive(); }

protected:
	virtual bool HasLevel(int number) const = 0;
	virtual std::unique_ptr<LevelState> BuildLevel(int number,
			const std::shared_ptr<Robot>& player) = 0;

private:
	friend class SaveStorage;

	void CheckLevelEnd();
	void EndPlayerTurn();
	void AddRankChoices(int old_rank);

	int mode_;
	Difficulty difficulty_;
	bool ability_used_ = false;
	int level_number_ = 1;
	int pending_choices_ = 1;
	bool won_ = false;
	bool end_turn_pending_ = false;
	std::shared_ptr<Robot> player_;
	std::unique_ptr<LevelState> level_;
};

#endif
