#include "slow_status.h"

#include <algorithm>

SlowStatus::SlowStatus(int turns) : turns_(std::max(1, turns)), is_new_(true) {}

StatusType SlowStatus::type() const {
	return StatusType::kSlow;
}

int SlowStatus::value() const {
	return turns_;
}

void SlowStatus::Stack(int value) {
	turns_ += value;
}

bool SlowStatus::BlocksMovement() const {
	return !IsExpired();
}

bool SlowStatus::BlocksAbilities() const {
	return false;
}

int SlowStatus::Absorb(int damage) {
	return damage;
}

void SlowStatus::OnAbilityAttempt() {}

void SlowStatus::OnTurnEnd(Robot&) {
	if (is_new_) {
		is_new_ = false;
		return;
	}
	--turns_;
}

bool SlowStatus::IsExpired() const {
	return turns_ <= 0;
}
