#include "save_storage.h"

#include <fstream>
#include <stdexcept>
#include <string>

#include "burn_status.h"
#include "fixed_levels.h"
#include "game.h"
#include "overload_status.h"
#include "random_levels.h"
#include "shield_status.h"
#include "slow_status.h"

namespace {

const char* const kSavePath = "robots.save";
const int kMaxValue = 1000000000;
const int kRandomLevelCount = 3;

}

std::unique_ptr<GameSession> SaveStorage::CreateGame(int mode) const {
	switch (mode) {
		case 1: return std::make_unique<Game<FixedLevels>>(mode);
		case 2: return std::make_unique<Game<RandomLevels<kRandomLevelCount>>>(mode);
		case 3: return std::make_unique<Game<RandomLevels<0>>>(mode);
		default: throw std::runtime_error("Invalid game mode.");
	}
}

void SaveStorage::Save(const GameSession& game) const {
	std::ofstream out(kSavePath);
	if (!out) {
		throw std::runtime_error("Cannot open save for writing.");
	}
	const LevelState& level = game.level();
	const RobotFactory& factory = *level.factory;
	out << "ROBOTS_2\n" << game.mode_ << ' ' << game.level_number_ << ' '
			<< game.pending_choices_ << ' ' << game.end_turn_pending_ << '\n';
	out << game.difficulty_.level() << ' ' << game.difficulty_.modifiers() << ' '
			<< game.ability_used_ << '\n';
	out << level.field.width() << ' ' << level.field.height() << '\n';
	for (int y = 0; y < level.field.height(); ++y) {
		for (int x = 0; x < level.field.width(); ++x) {
			Position position(x, y);
			auto statuses = level.field.StatusesAt(position);
			out << level.field.IsPassable(position) << ' ' << statuses.size();
			for (StatusType status : statuses) {
				out << ' ' << status;
			}
			out << '\n';
		}
	}
	out << factory.top_left_.x() << ' ' << factory.top_left_.y() << ' '
			<< factory.spawn_period_ << ' ' << factory.remaining_spawns_ << ' '
			<< factory.turns_since_spawn_ << ' ' << factory.enemy_rank_ << '\n';
	out << factory.random_engine_ << '\n' << level.cell_statuses.random_engine_ << '\n';
	auto robots = level.robots.AllRobots();
	out << robots.size() << '\n';
	for (const auto& robot : robots) {
		WriteRobot(out, *robot, level.robots.PositionOf(robot));
	}
	out.close();
	if (!out) {
		throw std::runtime_error("Cannot finish writing save.");
	}
}

void SaveStorage::WriteRobot(std::ostream& out, const Robot& robot,
		const Position& position) const {
	out << robot.faction() << ' ' << position.x() << ' ' << position.y() << '\n';
	out << robot.rank() << ' ' << robot.health() << ' ' << robot.max_health() << ' '
			<< robot.energy() << ' ' << robot.max_energy() << ' ' << robot.attack() << ' '
			<< robot.healing_power() << ' ' << robot.energy_regeneration_ << ' '
			<< robot.experience() << ' ' << robot.experience_threshold() << '\n';
	const auto& abilities = robot.abilities().abilities();
	out << abilities.size() << '\n';
	for (const auto& ability : abilities) {
		out << ability->type() << ' ' << ability->power() << ' ' << ability->energy_cost() << '\n';
	}
	const auto& statuses = robot.statuses().statuses();
	int active_count = 0;
	for (const auto& status : statuses) {
		if (!status->IsExpired()) {
			++active_count;
		}
	}
	out << active_count << '\n';
	for (const auto& status : statuses) {
		if (!status->IsExpired()) {
			const auto* slow = dynamic_cast<const SlowStatus*>(status.get());
			out << status->type() << ' ' << status->value() << ' '
					<< (slow && slow->is_new_) << '\n';
		}
	}
}

int SaveStorage::ReadInt(std::istream& input, int minimum, int maximum) const {
	int value = 0;
	if (!(input >> value) || value < minimum || value > maximum) {
		throw std::runtime_error("Invalid save data.");
	}
	return value;
}

std::unique_ptr<GameSession> SaveStorage::Load() const {
	std::ifstream in(kSavePath);
	std::string version;
	if (!(in >> version) || (version != "ROBOTS_1" && version != "ROBOTS_2")) {
		throw std::runtime_error("Save is missing or has an invalid format.");
	}
	auto game = CreateGame(ReadInt(in, 1, 3));
	game->level_number_ = ReadInt(in, 1, kMaxValue);
	if (!game->HasLevel(game->level_number_)) {
		throw std::runtime_error("Invalid saved level.");
	}
	game->pending_choices_ = ReadInt(in, 0, kMaxValue);
	game->end_turn_pending_ = ReadInt(in, 0, game->NeedsAbility() ? 1 : 0) != 0;
	if (version == "ROBOTS_2") {
		int difficulty = ReadInt(in, 0, 2);
		int modifiers = ReadInt(in, 0, 15);
		int count = 0;
		for (int flag = 1; flag <= 8; flag *= 2) {
			if ((modifiers & flag) != 0) {
				++count;
			}
		}
		if (count != difficulty) {
			throw std::runtime_error("Invalid difficulty modifiers.");
		}
		game->difficulty_ = Difficulty(difficulty, modifiers);
		game->ability_used_ = ReadInt(in, 0, game->difficulty_.Has(Difficulty::kOneAbility) ? 1 : 0) != 0;
	}
	int width = ReadInt(in, 10, 20);
	int height = ReadInt(in, 10, 20);
	game->level_ = std::make_unique<LevelState>(width, height);
	LevelState& level = *game->level_;
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			Position cell(x, y);
			bool passable = ReadInt(in, 0, 1) != 0;
			level.field.SetPassable(cell, passable);
			int count = ReadInt(in, 0, passable ? 2 : 0);
			for (int i = 0; i < count; ++i) {
				level.field.AddStatus(cell, static_cast<StatusType>(ReadInt(in, kSlow, kShield)));
			}
		}
	}
	int factory_x = ReadInt(in, 0, width - 2);
	int factory_y = ReadInt(in, 0, height - 2);
	for (int y = factory_y; y < factory_y + 2; ++y) {
		for (int x = factory_x; x < factory_x + 2; ++x) {
			if (level.field.IsPassable(Position(x, y))) {
				throw std::runtime_error("Factory must stand on blocked cells.");
			}
		}
	}
	int period = ReadInt(in, 1, kMaxValue);
	int remaining = ReadInt(in, 0, kMaxValue);
	level.factory = std::make_unique<RobotFactory>(Position(factory_x, factory_y), period, remaining);
	level.factory->turns_since_spawn_ = ReadInt(in, 0, kMaxValue);
	level.factory->enemy_rank_ = ReadInt(in, 1, 42);
	if (!(in >> level.factory->random_engine_ >> level.cell_statuses.random_engine_)) {
		throw std::runtime_error("Invalid random generator state in save.");
	}
	int robot_count = ReadInt(in, 1, width * height);
	for (int i = 0; i < robot_count; ++i) {
		ReadRobot(in, *game);
	}
	std::string extra;
	if (!game->player_ || game->pending_choices_ > game->player_->rank() ||
			(level.robots.RobotsOfFaction(kEnemy).empty() && level.factory->IsExhausted()) ||
			(in >> extra)) {
		throw std::runtime_error("Invalid end of save.");
	}
	return game;
}

void SaveStorage::ReadRobot(std::istream& in, GameSession& game) const {
	auto faction = static_cast<Faction>(ReadInt(in, kPlayer, kEnemy));
	int x = ReadInt(in, 0, game.level_->field.width() - 1);
	int y = ReadInt(in, 0, game.level_->field.height() - 1);
	Position position(x, y);
	if (!game.level_->field.IsPassable(position) || game.level_->robots.IsOccupied(position) ||
			(faction == kPlayer && game.player_)) {
		throw std::runtime_error("Invalid robot placement.");
	}
	int rank = ReadInt(in, 1, kMaxValue);
	int hp = ReadInt(in, 1, kMaxValue);
	int hp_max = ReadInt(in, hp, kMaxValue);
	int energy = ReadInt(in, 0, kMaxValue);
	int energy_max = ReadInt(in, energy > 0 ? energy : 1, kMaxValue);
	int attack = ReadInt(in, 1, kMaxValue);
	int heal = ReadInt(in, 1, kMaxValue);
	int regen = ReadInt(in, 1, kMaxValue);
	int xp = ReadInt(in, 0, kMaxValue - 1);
	int xp_max = ReadInt(in, xp + 1, kMaxValue);
	auto robot = std::make_shared<Robot>(faction, hp_max, attack, energy_max, heal, regen);
	robot->rank_ = rank;
	robot->health_ = BoundedValue(hp, hp_max);
	robot->energy_ = BoundedValue(energy, energy_max);
	robot->experience_ = BoundedValue(xp, xp_max);

	int ability_count = ReadInt(in, 0, 4);
	for (int i = 0; i < ability_count; ++i) {
		auto type = static_cast<AbilityType>(ReadInt(in, kSplashStrike, kTeleport));
		int power = ReadInt(in, 1, kMaxValue);
		int cost = ReadInt(in, 1, kMaxValue);
		auto ability = AbilityFactory().Create(type);
		for (int upgrade = 0; upgrade < rank &&
				(ability->power() < power || ability->energy_cost() > cost); ++upgrade) {
			int old_power = ability->power();
			int old_cost = ability->energy_cost();
			ability->Upgrade();
			if (ability->power() == old_power && ability->energy_cost() == old_cost) {
				break;
			}
		}
		if (robot->abilities().Has(type) || ability->power() != power ||
				ability->energy_cost() != cost) {
			throw std::runtime_error("Invalid saved ability.");
		}
		robot->abilities().Add(std::move(ability));
	}

	bool seen[4] = {};
	int status_count = ReadInt(in, 0, 4);
	for (int i = 0; i < status_count; ++i) {
		int type = ReadInt(in, kSlow, kShield);
		int value = ReadInt(in, 1, type == kOverload ? 1 : kMaxValue);
		bool is_new = ReadInt(in, 0, type == kSlow ? 1 : 0) != 0;
		if (seen[type]) {
			throw std::runtime_error("Duplicate saved status.");
		}
		seen[type] = true;
		switch (type) {
			case kSlow: {
				auto slow = std::make_unique<SlowStatus>(value);
				slow->is_new_ = is_new;
				robot->statuses().Add(std::move(slow));
				break;
			}
			case kOverload: robot->statuses().Add(std::make_unique<OverloadStatus>()); break;
			case kBurn: robot->statuses().Add(std::make_unique<BurnStatus>(value)); break;
			case kShield: robot->statuses().Add(std::make_unique<ShieldStatus>(value)); break;
		}
	}
	game.level_->robots.Add(robot, position);
	if (faction == kPlayer) {
		game.player_ = robot;
	}
}
