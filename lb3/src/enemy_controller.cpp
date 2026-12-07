#include "enemy_controller.h"

#include <cstdlib>

namespace {

const int kTeleportTriggerDistance = 5;

}

EnemyController::EnemyController(const Field& field, const RobotRegistry& registry,
		MovementSystem& movement_system, AbilitySystem& ability_system)
		: field_(field),
			registry_(registry),
			movement_system_(movement_system),
			ability_system_(ability_system) {}

void EnemyController::MakeTurn(const std::shared_ptr<Robot>& enemy,
		const std::shared_ptr<Robot>& target) {
	HealIfWounded(enemy);
	TeleportIfFar(enemy, target);
	StepTowards(enemy, target);
}

void EnemyController::HealIfWounded(const std::shared_ptr<Robot>& enemy) {
	if (!enemy->abilities().Has(AbilityType::kHeal)) {
		return;
	}
	Position position = registry_.PositionOf(enemy);
	while (enemy->health() * 2 < enemy->max_health()) {
		AbilityResult result = ability_system_.Use(enemy, AbilityType::kHeal, position);
		if (result != AbilityResult::kSuccess) {
			return;
		}
	}
}

void EnemyController::TeleportIfFar(const std::shared_ptr<Robot>& enemy,
		const std::shared_ptr<Robot>& target) {
	if (!enemy->abilities().Has(AbilityType::kTeleport)) {
		return;
	}
	Position enemy_position = registry_.PositionOf(enemy);
	Position target_position = registry_.PositionOf(target);
	int best_distance = enemy_position.DistanceTo(target_position);
	if (best_distance <= kTeleportTriggerDistance) {
		return;
	}
	int range = enemy->abilities().Get(AbilityType::kTeleport).power();
	Position best_position = enemy_position;
	for (int y = enemy_position.y() - range; y <= enemy_position.y() + range; ++y) {
		for (int x = enemy_position.x() - range; x <= enemy_position.x() + range; ++x) {
			Position candidate(x, y);
			if (!field_.IsPassable(candidate) || registry_.IsOccupied(candidate)) {
				continue;
			}
			int distance = candidate.DistanceTo(target_position);
			if (distance < best_distance) {
				best_distance = distance;
				best_position = candidate;
			}
		}
	}
	if (!(best_position == enemy_position)) {
		ability_system_.Use(enemy, AbilityType::kTeleport, best_position);
	}
}

void EnemyController::StepTowards(const std::shared_ptr<Robot>& enemy,
		const std::shared_ptr<Robot>& target) {
	Position enemy_position = registry_.PositionOf(enemy);
	Position target_position = registry_.PositionOf(target);
	int delta_x = target_position.x() - enemy_position.x();
	int delta_y = target_position.y() - enemy_position.y();

	Direction horizontal = delta_x > 0 ? Direction::kRight : Direction::kLeft;
	Direction vertical = delta_y > 0 ? Direction::kDown : Direction::kUp;
	bool is_horizontal_first = std::abs(delta_x) >= std::abs(delta_y);

	Direction main_direction = is_horizontal_first ? horizontal : vertical;
	Direction spare_direction = is_horizontal_first ? vertical : horizontal;
	bool is_spare_useful = is_horizontal_first ? delta_y != 0 : delta_x != 0;

	if (movement_system_.TryMove(enemy, main_direction)) {
		return;
	}
	if (is_spare_useful) {
		movement_system_.TryMove(enemy, spare_direction);
	}
}
