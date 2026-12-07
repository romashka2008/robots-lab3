#ifndef ENEMY_CONTROLLER_H_
#define ENEMY_CONTROLLER_H_

#include <memory>

#include "ability_system.h"
#include "field.h"
#include "movement_system.h"
#include "robot.h"
#include "robot_registry.h"

class EnemyController {
public:
	EnemyController(const Field& field, const RobotRegistry& registry,
			MovementSystem& movement_system, AbilitySystem& ability_system);

	void MakeTurn(const std::shared_ptr<Robot>& enemy,
			const std::shared_ptr<Robot>& target);

private:
	void HealIfWounded(const std::shared_ptr<Robot>& enemy);
	void TeleportIfFar(const std::shared_ptr<Robot>& enemy,
			const std::shared_ptr<Robot>& target);
	void StepTowards(const std::shared_ptr<Robot>& enemy,
			const std::shared_ptr<Robot>& target);

	const Field& field_;
	const RobotRegistry& registry_;
	MovementSystem& movement_system_;
	AbilitySystem& ability_system_;
};

#endif
