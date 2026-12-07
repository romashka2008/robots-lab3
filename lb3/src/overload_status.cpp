#include "overload_status.h"

OverloadStatus::OverloadStatus() : is_active_(true) {}

StatusType OverloadStatus::type() const {
	return StatusType::kOverload;
}

int OverloadStatus::value() const {
	return is_active_ ? 1 : 0;
}

void OverloadStatus::Stack(int) {}

bool OverloadStatus::BlocksMovement() const {
	return false;
}

bool OverloadStatus::BlocksAbilities() const {
	return is_active_;
}

int OverloadStatus::Absorb(int damage) {
	return damage;
}

void OverloadStatus::OnAbilityAttempt() {
	is_active_ = false;
}

void OverloadStatus::OnTurnEnd(Robot&) {}

bool OverloadStatus::IsExpired() const {
	return !is_active_;
}
