#include "console_input.h"

#include <cstdio>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#endif

bool ConsoleInput::LoadKeys() {
	return bindings_.Load("controls.txt");
}

std::string ConsoleInput::Help() const {
	return bindings_.Help();
}

int ConsoleInput::ReadKey() const {
#ifdef _WIN32
	if (_isatty(_fileno(stdin))) {
		int key = _getch();
		if (key == 0 || key == 224) {
			_getch();
			return ' ';
		}
		return key;
	}
#endif
	std::string line;
	if (!std::getline(std::cin, line)) {
		return EOF;
	}
	return line.empty() ? ' ' : line[0];
}

int ConsoleInput::ReadMenuChoice() const {
	return ReadKey();
}

PlayerCommand ConsoleInput::ReadCommand(bool choose_ability) const {
	int key = ReadKey();
	if (key == EOF) {
		return PlayerCommand(kQuit);
	}
	Command command = bindings_.Find(static_cast<char>(key));
	if (choose_ability && key >= '1' && key <= '4') {
		return PlayerCommand(static_cast<AbilityType>(key - '1'), Position(0, 0));
	}
	if (choose_ability && command != kQuit && command != kSave &&
			command != kLoad && command != kDisplayMode) {
		return PlayerCommand(kUnknown);
	}
	return PlayerCommand(command);
}

PlayerCommand ConsoleInput::ReadAbility() const {

	std::string line;
	if (!std::getline(std::cin, line)) {
		return PlayerCommand(kQuit);
	}
	std::istringstream input(line);
	int number = 0;
	int x = 0;
	int y = 0;
	if (!(input >> number) || number < 1 || number > 4) {
		return PlayerCommand(kUnknown);
	}
	auto type = static_cast<AbilityType>(number - 1);
	if ((type == kLongStrike || type == kTeleport) && !(input >> x >> y)) {
		return PlayerCommand(kUnknown);
	}
	std::string extra;
	if (input >> extra) {
		return PlayerCommand(kUnknown);
	}
	return PlayerCommand(type, Position(x, y));
}
