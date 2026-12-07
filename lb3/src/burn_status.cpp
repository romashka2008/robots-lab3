#include "burn_status.h"

#include <algorithm>

#include "robot.h"

namespace {

const int kBurnDamage = 5;

}

BurnStatus::BurnStatus(int turns) : turns_(std::max(1, turns)) {}

StatusType BurnStatus::type() const {
	return StatusType::kBurn;
}

int BurnStatus::value() const {
	return turns_;
}

void BurnStatus::Stack(int value) {
	turns_ += value;
}

bool BurnStatus::BlocksMovement() const {
	return false;
}

bool BurnStatus::BlocksAbilities() const {
	return false;
}

int BurnStatus::Absorb(int damage) {
	return damage;
}

void BurnStatus::OnAbilityAttempt() {}

void BurnStatus::OnTurnEnd(Robot& robot) {
	if (IsExpired()) {
		return;
	}
	robot.TakeDamage(kBurnDamage);
	--turns_;
}

bool BurnStatus::IsExpired() const {
	return turns_ <= 0;
}
