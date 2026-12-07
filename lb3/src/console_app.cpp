#include "console_app.h"

#include <cstdio>
#include <stdexcept>

void ConsoleApp::Run() {
	if (!renderer_.StyleLoaded()) {
		renderer_.ShowMessage("Cannot read display.txt. Default style is used.");
	}
	if (!input_.LoadKeys()) {
		renderer_.ShowMessage("Cannot read controls.txt. Default keys are used.");
	}
	while (true) {
		renderer_.ShowMessage("\n1 Fixed levels  2 Random levels  3 Endless  4 Load  0 Exit");
		int choice = input_.ReadMenuChoice();
		if (choice == '0' || choice == EOF) {
			return;
		}
		try {
			if (choice >= '1' && choice <= '3') {
				auto game = storage_.CreateGame(choice - '0');
				renderer_.ShowMessage("Difficulty: 1 Normal  2 Hard  3 Expert  0 Back");
				int difficulty = input_.ReadMenuChoice();
				if (difficulty < '1' || difficulty > '3') {
					continue;
				}
				game->Start(difficulty - '1');
				Play(std::move(game));
			} else if (choice == '4') {
				Play(storage_.Load());
			}
		} catch (const std::exception& error) {
			renderer_.ShowMessage(error.what());
		}
	}
}

void ConsoleApp::Play(std::unique_ptr<GameSession> game) {
	while (true) {
		const auto& level = game->level();
		renderer_.ShowMessage("\nLevel " + std::to_string(game->level_number()));
		renderer_.Render(level.field, level.robots, *level.factory, game->player());
		if (game->Won() || game->Lost()) {
			renderer_.ShowMessage(game->Won() ? "Victory!" : "Defeat!");
			return;
		}
		ShowDifficulty(game->difficulty());
		renderer_.ShowMessage(input_.Help());
		if (game->NeedsAbility()) {
			bool can_upgrade = !game->difficulty().Has(Difficulty::kNoUpgrades);
			renderer_.ShowAbilityMenu(game->player(), can_upgrade ?
					"Choose or upgrade an ability:" : "Choose a new ability:", can_upgrade);
		}
		PlayerCommand command = input_.ReadCommand(game->NeedsAbility());
		if (command.type() == kUseAbility && !game->NeedsAbility()) {
			renderer_.ShowMessage("Ability: 1 splash, 2 x y long, 3 heal, 4 x y teleport");
			command = input_.ReadAbility();
		}
		try {
			switch (command.type()) {
				case kQuit: return;
				case kDisplayMode:
					renderer_.NextMode();
					break;
				case kSave:
					storage_.Save(*game);
					renderer_.ShowMessage("Game saved.");
					break;
				case kLoad:
					game = storage_.Load();
					renderer_.ShowMessage("Game loaded.");
					break;
				case kUseAbility:
					if (game->NeedsAbility()) {
						if (!game->ChooseAbility(command.ability())) {
							renderer_.ShowMessage("Upgrades are disabled. Choose a new ability.");
						}
					} else {
						renderer_.ShowAbilityResult(game->UseAbility(command));
					}
					break;
				default:
					if (!game->Act(command)) {
						renderer_.ShowMessage("Unknown command or impossible action.");
					}
					break;
			}
		} catch (const std::exception& error) {
			renderer_.ShowMessage(error.what());
		}
	}
}

void ConsoleApp::ShowDifficulty(const Difficulty& difficulty) const {
	const char* names[] = {"Normal", "Hard", "Expert"};
	renderer_.ShowMessage(std::string("Difficulty: ") + names[difficulty.level()]);
	if (difficulty.Has(Difficulty::kOneAbility)) {
		renderer_.ShowMessage("Modifier: one ability per turn");
	}
	if (difficulty.Has(Difficulty::kRandomStatus)) {
		renderer_.ShowMessage("Modifier: random status each turn");
	}
	if (difficulty.Has(Difficulty::kKeepStatuses)) {
		renderer_.ShowMessage("Modifier: statuses carry over to the next level");
	}
	if (difficulty.Has(Difficulty::kNoUpgrades)) {
		renderer_.ShowMessage("Modifier: no ability upgrades");
	}
}
