#include "cell_status_system.h"

#include <vector>

#include "burn_status.h"
#include "overload_status.h"
#include "shield_status.h"
#include "slow_status.h"

namespace {

const int kSlowTurns = 1;
const int kBurnTurns = 3;
const int kShieldAmount = 10;

}

CellStatusSystem::CellStatusSystem(Field& field)
		: field_(field), random_engine_(std::random_device{}()) {}

void CellStatusSystem::ApplyTo(Robot& robot, const Position& position) {
	std::vector<StatusType> statuses = field_.StatusesAt(position);
	if (statuses.empty()) {
		return;
	}
	for (StatusType status : statuses) {
		robot.statuses().Add(CreateStatus(status));
	}
	std::uniform_int_distribution<int> index_distribution(
			0, static_cast<int>(statuses.size()) - 1);
	field_.RemoveStatus(position, index_distribution(random_engine_));
}

void CellStatusSystem::ApplyRandomTo(Robot& robot) {
	std::uniform_int_distribution<int> type(kSlow, kShield);
	robot.statuses().Add(CreateStatus(static_cast<StatusType>(type(random_engine_))));
}

std::unique_ptr<Status> CellStatusSystem::CreateStatus(StatusType type) const {
	switch (type) {
		case StatusType::kSlow:
			return std::make_unique<SlowStatus>(kSlowTurns);
		case StatusType::kOverload:
			return std::make_unique<OverloadStatus>();
		case StatusType::kBurn:
			return std::make_unique<BurnStatus>(kBurnTurns);
		case StatusType::kShield:
			return std::make_unique<ShieldStatus>(kShieldAmount);
	}
	return std::make_unique<OverloadStatus>();
}
