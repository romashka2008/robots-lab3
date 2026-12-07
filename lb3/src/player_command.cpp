#include "player_command.h"

PlayerCommand::PlayerCommand(Command type)
		: type_(type), ability_(AbilityType::kSplashStrike), target_(0, 0) {}

PlayerCommand::PlayerCommand(AbilityType ability, const Position& target)
		: type_(Command::kUseAbility), ability_(ability), target_(target) {}

Command PlayerCommand::type() const {
	return type_;
}

AbilityType PlayerCommand::ability() const {
	return ability_;
}

const Position& PlayerCommand::target() const {
	return target_;
}
