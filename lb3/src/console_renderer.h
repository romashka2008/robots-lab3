#ifndef CONSOLE_RENDERER_H_
#define CONSOLE_RENDERER_H_

#include <string>

#include "display_style.h"
#include "field.h"
#include "game_types.h"
#include "position.h"
#include "robot.h"
#include "robot_factory.h"
#include "robot_registry.h"

class ConsoleRenderer {
public:
	explicit ConsoleRenderer(const DisplayStyle& style);
	void NextMode();
	bool StyleLoaded() const { return style_.loaded(); }

	void Render(const Field& field, const RobotRegistry& registry,
			const RobotFactory& factory, const Robot& player) const;
	void ShowAbilityMenu(const Robot& player, const std::string& title,
			bool can_upgrade) const;
	void ShowAbilityResult(AbilityResult result) const;
	void ShowMessage(const std::string& message) const;

private:
	DisplayStyle::Tile TileAt(const Field& field, const RobotRegistry& registry,
			const RobotFactory& factory, const Position& position) const;
	void PrintPlayerStats(const Robot& player, int enemies_left,
			int factory_spawns_left) const;
	void PrintAbilities(const Robot& player) const;
	void PrintStatuses(const Robot& player) const;
	std::string AbilityName(AbilityType type) const;
	std::string AbilityPowerName(AbilityType type) const;
	std::string StatusName(StatusType type) const;

	DisplayStyle style_;
	DisplayStyle::Mode mode_ = DisplayStyle::kStandard;
	bool use_color_ = false;
};

#endif
