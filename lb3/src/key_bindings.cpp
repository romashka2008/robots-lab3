#include "key_bindings.h"

#include <algorithm>
#include <cctype>
#include <fstream>

namespace {

const std::array<std::string, 10> kNames{{
		"up", "down", "left", "right", "skip", "ability", "menu", "save", "load", "view"}};

}

bool KeyBindings::Load(const std::string& path) {
	*this = KeyBindings();
	std::ifstream file(path);
	std::array<char, 10> candidate{};
	std::string name;
	std::string key;
	while (file >> name) {
		if (!(file >> key) || key.size() != 1 ||
				!std::isalpha(static_cast<unsigned char>(key[0]))) {
			return false;
		}
		auto position = std::find(kNames.begin(), kNames.end(), name);
		if (position == kNames.end()) {
			return false;
		}
		char letter = static_cast<char>(std::tolower(static_cast<unsigned char>(key[0])));
		auto index = position - kNames.begin();
		if (candidate[index] || std::find(candidate.begin(), candidate.end(), letter) != candidate.end()) {
			return false;
		}
		candidate[index] = letter;
	}
	if (!file.eof() || std::find(candidate.begin(), candidate.end(), '\0') != candidate.end()) {
		return false;
	}
	keys_ = candidate;
	return true;
}

Command KeyBindings::Find(char key) const {
	key = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
	auto position = std::find(keys_.begin(), keys_.end(), key);
	return position == keys_.end() ? kUnknown : static_cast<Command>(position - keys_.begin());
}

std::string KeyBindings::Help() const {
	std::string help;
	for (std::size_t i = 0; i < keys_.size(); ++i) {
		help += kNames[i] + "=" + keys_[i] + "  ";
	}
	return help;
}
