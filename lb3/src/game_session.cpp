#include "game_session.h"

GameSession::GameSession(int mode) : mode_(mode) {}

void GameSession::Start(int difficulty) {
	difficulty_ = Difficulty(difficulty);
	player_ = std::make_shared<Robot>(Faction::kPlayer, 120, 20, 20, 20, 2);
	level_ = BuildLevel(level_number_, player_);
}

bool GameSession::NeedsAbility() const {
	return pending_choices_ > 0;
}

bool GameSession::ChooseAbility(AbilityType type) {
	if (!NeedsAbility() || type < kSplashStrike || type > kTeleport) {
		return false;
	}
	AbilitySet& abilities = player_->abilities();
	if (abilities.Has(type)) {
		if (difficulty_.Has(Difficulty::kNoUpgrades)) {
			return false;
		}
		abilities.Get(type).Upgrade();
	} else {
		abilities.Add(AbilityFactory().Create(type));
	}
	--pending_choices_;
	if (!NeedsAbility() && end_turn_pending_) {
		EndPlayerTurn();
	}
	return true;
}

bool GameSession::Act(const PlayerCommand& command) {
	if (NeedsAbility() || Won() || Lost()) {
		return false;
	}
	int rank = player_->rank();
	bool moved = false;
	switch (command.type()) {
		case kMoveUp: moved = level_->movement.TryMove(player_, kUp); break;
		case kMoveDown: moved = level_->movement.TryMove(player_, kDown); break;
		case kMoveLeft: moved = level_->movement.TryMove(player_, kLeft); break;
		case kMoveRight: moved = level_->movement.TryMove(player_, kRight); break;
		case kSkipTurn: moved = true; break;
		default: return false;
	}
	if (!moved) {
		return false;
	}

	if (Lost()) {
		return true;
	}
	AddRankChoices(rank);
	level_->robots.RemoveDestroyed();
	if (level_->robots.RobotsOfFaction(kEnemy).empty() && level_->factory->IsExhausted()) {
		CheckLevelEnd();
	} else if (NeedsAbility()) {
		end_turn_pending_ = true;
	} else {
		EndPlayerTurn();
	}
	return true;
}

void GameSession::AddRankChoices(int old_rank) {
	pending_choices_ += player_->rank() - old_rank;
	if (difficulty_.Has(Difficulty::kNoUpgrades)) {
		int available = 4 - static_cast<int>(player_->abilities().abilities().size());
		if (pending_choices_ > available) {
			pending_choices_ = available;
		}
	}
}

void GameSession::EndPlayerTurn() {
	ability_used_ = false;
	end_turn_pending_ = false;
	for (const auto& enemy : level_->robots.RobotsOfFaction(kEnemy)) {
		level_->enemies.MakeTurn(enemy, player_);
		if (Lost()) {
			return;
		}
	}
	if (difficulty_.Has(Difficulty::kRandomStatus)) {
		level_->cell_statuses.ApplyRandomTo(*player_);
	}
	for (const auto& robot : level_->robots.AllRobots()) {
		robot->EndTurn();
	}
	if (!Lost()) {
		level_->robots.RemoveDestroyed();
		level_->factory->PassTurn(level_->field, level_->robots);
		CheckLevelEnd();
	}
}

AbilityResult GameSession::UseAbility(const PlayerCommand& command) {
	if (NeedsAbility() || Won() || Lost()) {
		return kInvalidTarget;
	}
	int rank = player_->rank();
	if (difficulty_.Has(Difficulty::kOneAbility) && ability_used_) {
		return kAbilityLimit;
	}
	AbilityResult result = level_->abilities.Use(player_, command.ability(), command.target());
	if (result == kSuccess && difficulty_.Has(Difficulty::kOneAbility)) {
		ability_used_ = true;
	}
	AddRankChoices(rank);
	level_->robots.RemoveDestroyed();
	CheckLevelEnd();
	return result;
}

void GameSession::CheckLevelEnd() {
	if (Lost() || !level_->robots.RobotsOfFaction(kEnemy).empty() ||
			!level_->factory->IsExhausted()) {
		return;
	}
	if (!HasLevel(level_number_ + 1)) {
		won_ = true;
		return;
	}
	auto next = BuildLevel(level_number_ + 1, player_);
	player_->ResetForNextLevel(difficulty_.Has(Difficulty::kKeepStatuses));
	ability_used_ = false;
	level_ = std::move(next);
	++level_number_;
}
