#include "shield_status.h"

#include <algorithm>

ShieldStatus::ShieldStatus(int amount) : amount_(std::max(1, amount)) {}

StatusType ShieldStatus::type() const {
	return StatusType::kShield;
}

int ShieldStatus::value() const {
	return amount_;
}

void ShieldStatus::Stack(int value) {
	amount_ += value;
}

bool ShieldStatus::BlocksMovement() const {
	return false;
}

bool ShieldStatus::BlocksAbilities() const {
	return false;
}

int ShieldStatus::Absorb(int damage) {
	if (damage <= amount_) {
		amount_ -= damage;
		return 0;
	}
	int damage_left = damage - amount_;
	amount_ = 0;
	return damage_left;
}

void ShieldStatus::OnAbilityAttempt() {}

void ShieldStatus::OnTurnEnd(Robot&) {}

bool ShieldStatus::IsExpired() const {
	return amount_ <= 0;
}
