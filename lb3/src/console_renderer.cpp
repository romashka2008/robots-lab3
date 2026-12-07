#include "console_renderer.h"

#include <iomanip>
#include <iostream>
#include <memory>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace {

const int kAbilityCount = 4;

}

ConsoleRenderer::ConsoleRenderer(const DisplayStyle& style) : style_(style) {
#ifdef _WIN32
	HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD mode = 0;
	use_color_ = GetConsoleMode(output, &mode) &&
			SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
	use_color_ = isatty(STDOUT_FILENO);
#endif
}

void ConsoleRenderer::NextMode() {
	mode_ = static_cast<DisplayStyle::Mode>((mode_ + 1) % DisplayStyle::kModeCount);
}

void ConsoleRenderer::Render(const Field& field, const RobotRegistry& registry,
		const RobotFactory& factory, const Robot& player) const {
	const char* names[] = {"standard", "enemies", "walls", "statuses"};
	std::cout << "View: " << names[mode_] << "\n\n  ";
	for (int x = 0; x < field.width(); ++x) {
		std::cout << std::setw(3) << x;
	}
	std::cout << '\n';
	for (int y = 0; y < field.height(); ++y) {
		std::cout << std::setw(2) << y;
		for (int x = 0; x < field.width(); ++x) {
			auto tile = TileAt(field, registry, factory, Position(x, y));
			int color = style_.Color(mode_, tile);
			if (use_color_ && color != 0) {
				std::cout << "\x1b[" << color << 'm';
			}
			std::cout << std::setw(3) << style_.Symbol(mode_, tile);
			if (use_color_ && color != 0) {
				std::cout << "\x1b[0m";
			}
		}
		std::cout << '\n';
	}
	int enemies_left = static_cast<int>(registry.RobotsOfFaction(Faction::kEnemy).size());
	PrintPlayerStats(player, enemies_left, factory.remaining_spawns());

}

void ConsoleRenderer::ShowAbilityMenu(const Robot& player, const std::string& title,
		bool can_upgrade) const {
	std::cout << '\n' << title << '\n';
	for (int index = 0; index < kAbilityCount; ++index) {
		AbilityType type = static_cast<AbilityType>(index);
		std::cout << index + 1 << " - " << AbilityName(type);
		if (player.abilities().Has(type)) {
			std::cout << (can_upgrade ? " (upgrade)" : " (upgrade unavailable)");
		} else {
			std::cout << " (new)";
		}
		std::cout << '\n';
	}
	std::cout << "> ";
}

void ConsoleRenderer::ShowAbilityResult(AbilityResult result) const {
	switch (result) {
		case AbilityResult::kSuccess:
			ShowMessage("Ability used.");
			break;
		case AbilityResult::kNotLearned:
			ShowMessage("You do not have this ability.");
			break;
		case AbilityResult::kOverloaded:
			ShowMessage("Overload! The ability did not work, overload is gone.");
			break;
		case AbilityResult::kNoEnergy:
			ShowMessage("Not enough energy.");
			break;
		case AbilityResult::kAbilityLimit:
			ShowMessage("Only one ability can be used per turn.");
			break;
		case AbilityResult::kInvalidTarget:
			ShowMessage("Wrong target or nobody to hit.");
			break;
	}
}

void ConsoleRenderer::ShowMessage(const std::string& message) const {
	std::cout << message << '\n';
}

DisplayStyle::Tile ConsoleRenderer::TileAt(const Field& field, const RobotRegistry& registry,
		const RobotFactory& factory, const Position& position) const {
	if (factory.Occupies(position)) {
		return DisplayStyle::kFactoryTile;
	}
	std::shared_ptr<Robot> robot = registry.FindAt(position);
	if (robot != nullptr) {
		return robot->faction() == Faction::kPlayer ? DisplayStyle::kPlayerTile : DisplayStyle::kEnemyTile;
	}
	if (!field.IsPassable(position)) {
		return DisplayStyle::kWallTile;
	}
	return field.StatusesAt(position).empty() ? DisplayStyle::kEmptyTile : DisplayStyle::kStatusTile;
}

void ConsoleRenderer::PrintPlayerStats(const Robot& player, int enemies_left,
		int factory_spawns_left) const {
	std::cout << "HP: " << player.health() << "/" << player.max_health()
			<< "  Energy: " << player.energy() << "/" << player.max_energy()
			<< "  Attack: " << player.attack()
			<< "  Rank: " << player.rank()
			<< "  XP: " << player.experience() << "/" << player.experience_threshold() << '\n';
	PrintAbilities(player);
	PrintStatuses(player);
	std::cout << "Enemies left: " << enemies_left
			<< "  Factory robots left: " << factory_spawns_left << '\n';
}

void ConsoleRenderer::PrintAbilities(const Robot& player) const {
	std::cout << "Abilities:";
	for (const std::unique_ptr<Ability>& ability : player.abilities().abilities()) {
		std::cout << "  [" << ability->type() + 1 << "] " << AbilityName(ability->type())
				<< " (" << AbilityPowerName(ability->type()) << " " << ability->power()
				<< ", cost " << ability->energy_cost() << ")";
	}
	std::cout << '\n';
}

void ConsoleRenderer::PrintStatuses(const Robot& player) const {
	std::cout << "Statuses:";
	bool has_any = false;
	for (const std::unique_ptr<Status>& status : player.statuses().statuses()) {
		if (!status->IsExpired()) {
			std::cout << "  " << StatusName(status->type()) << " " << status->value();
			has_any = true;
		}
	}
	if (!has_any) {
		std::cout << "  none";
	}
	std::cout << '\n';
}

std::string ConsoleRenderer::AbilityName(AbilityType type) const {
	switch (type) {
		case AbilityType::kSplashStrike:
			return "Splash strike";
		case AbilityType::kLongStrike:
			return "Long strike";
		case AbilityType::kHeal:
			return "Heal";
		case AbilityType::kTeleport:
			return "Teleport";
	}
	return "";
}

std::string ConsoleRenderer::AbilityPowerName(AbilityType type) const {
	switch (type) {
		case AbilityType::kSplashStrike:
			return "radius";
		case AbilityType::kLongStrike:
			return "damage %";
		case AbilityType::kHeal:
			return "heal";
		case AbilityType::kTeleport:
			return "range";
	}
	return "";
}

std::string ConsoleRenderer::StatusName(StatusType type) const {
	switch (type) {
		case StatusType::kSlow:
			return "Slow";
		case StatusType::kOverload:
			return "Overload";
		case StatusType::kBurn:
			return "Burn";
		case StatusType::kShield:
			return "Shield";
	}
	return "";
}
