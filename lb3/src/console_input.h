#ifndef CONSOLE_INPUT_H_
#define CONSOLE_INPUT_H_

#include "key_bindings.h"
#include "player_command.h"

class ConsoleInput {
public:
	bool LoadKeys();
	std::string Help() const;
	int ReadMenuChoice() const;
	PlayerCommand ReadCommand(bool choose_ability) const;
	PlayerCommand ReadAbility() const;

private:
	int ReadKey() const;

	KeyBindings bindings_;
};

#endif
