#ifndef PLAYER_COMMAND_H_
#define PLAYER_COMMAND_H_

#include "game_types.h"
#include "position.h"

class PlayerCommand {
public:
	explicit PlayerCommand(Command type);
	PlayerCommand(AbilityType ability, const Position& target);

	Command type() const;
	AbilityType ability() const;
	const Position& target() const;

private:
	Command type_;
	AbilityType ability_;
	Position target_;
};

#endif
