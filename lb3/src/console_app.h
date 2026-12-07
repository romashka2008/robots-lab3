#ifndef CONSOLE_APP_H_
#define CONSOLE_APP_H_

#include "console_input.h"
#include "console_renderer.h"
#include "save_storage.h"

class ConsoleApp {
public:
	explicit ConsoleApp(ConsoleRenderer& renderer) : renderer_(renderer) {}
	void Run();

private:
	void Play(std::unique_ptr<GameSession> game);
	void ShowDifficulty(const Difficulty& difficulty) const;

	ConsoleInput input_;
	ConsoleRenderer& renderer_;
	SaveStorage storage_;
};

#endif
