#ifndef KEY_BINDINGS_H_
#define KEY_BINDINGS_H_

#include <array>
#include <string>
#include "game_types.h"

class KeyBindings {
public:
	bool Load(const std::string& path);
	Command Find(char key) const;
	std::string Help() const;

private:
	std::array<char, 10> keys_{{'w', 's', 'a', 'd', 'e', 'b', 'q', 'f', 'l', 'v'}};
};

#endif
