#include "robot.h"

#include <algorithm>

namespace {

const int kInitialExperienceThreshold = 100;
const int kExperienceThresholdStep = 50;
const int kExperienceForDestroying = 50;
const int kInteractionEnergyCost = 3;
const int kRankGrowthPercent = 20;

}

Robot::Robot(Faction faction, int max_health, int attack, int max_energy,
		int healing_power, int energy_regeneration)
		: faction_(faction),
			health_(max_health, max_health),
			energy_(max_energy, max_energy),
			experience_(0, kInitialExperienceThreshold),
			attack_(std::max(1, attack)),
			healing_power_(std::max(1, healing_power)),
			energy_regeneration_(std::max(1, energy_regeneration)),
			rank_(1) {}

Faction Robot::faction() const {
	return faction_;
}

int Robot::health() const {
	return health_.current();
}

int Robot::max_health() const {
	return health_.maximum();
}

int Robot::energy() const {
	return energy_.current();
}

int Robot::max_energy() const {
	return energy_.maximum();
}

int Robot::attack() const {
	return attack_;
}

int Robot::healing_power() const {
	return healing_power_;
}

int Robot::experience() const {
	return experience_.current();
}

int Robot::experience_threshold() const {
	return experience_.maximum();
}

int Robot::rank() const {
	return rank_;
}

bool Robot::IsAlive() const {
	return !health_.IsEmpty();
}

bool Robot::IsAllyOf(const Robot& other) const {
	return faction_ == other.faction_;
}

AbilitySet& Robot::abilities() {
	return abilities_;
}

const AbilitySet& Robot::abilities() const {
	return abilities_;
}

StatusList& Robot::statuses() {
	return statuses_;
}

const StatusList& Robot::statuses() const {
	return statuses_;
}

void Robot::SetAttack(int attack) {
	attack_ = std::max(1, attack);
}

void Robot::SetHealingPower(int healing_power) {
	healing_power_ = std::max(1, healing_power);
}

void Robot::TakeDamage(int amount) {
	health_.Decrease(statuses_.Absorb(amount));
}

void Robot::Heal(int amount) {
	health_.Increase(amount);
}

bool Robot::TrySpendEnergy(int amount) {
	if (amount > energy_.current()) {
		return false;
	}
	energy_.Decrease(amount);
	return true;
}

void Robot::ResetForNextLevel(bool keep_statuses) {
	energy_.Increase(energy_.maximum() - energy_.current());
	if (!keep_statuses) {
		statuses_ = StatusList();
	}
}

void Robot::EndTurn() {
	statuses_.EndTurn(*this);
	energy_.Increase(energy_regeneration_);
}

void Robot::SetInitialRank(int rank) {
	while (rank_ < rank) {
		RankUp();
	}
	health_.Increase(health_.maximum() - health_.current());
	ResetForNextLevel();
}

void Robot::GainExperience(int amount) {
	experience_.Increase(amount);
	if (experience_.IsFull()) {
		RankUp();
	}
}

bool Robot::InteractWith(Robot& other) {
	if (!TrySpendEnergy(kInteractionEnergyCost)) {
		return false;
	}
	if (IsAllyOf(other)) {
		other.Heal(healing_power_);
		return true;
	}
	DealDamage(other, attack_);
	return true;
}

void Robot::DealDamage(Robot& target, int damage) {
	if (!target.IsAlive()) {
		return;
	}
	target.TakeDamage(damage);
	if (!target.IsAlive()) {
		GainExperience(kExperienceForDestroying);
	}
}

void Robot::RankUp() {
	++rank_;
	health_.SetMaximum(health_.maximum() + GrowthOf(health_.maximum()));
	energy_.SetMaximum(energy_.maximum() + GrowthOf(energy_.maximum()));
	attack_ += GrowthOf(attack_);
	healing_power_ += GrowthOf(healing_power_);
	experience_.Clear();
	experience_.SetMaximum(experience_.maximum() + kExperienceThresholdStep);
}

int Robot::GrowthOf(int value) const {
	int growth = static_cast<int>(1LL * value * kRankGrowthPercent / 100);
	int remainder = static_cast<int>(1LL * value * kRankGrowthPercent % 100);
	if (remainder > 0) {
		growth = growth + 1;
	}
	return growth;
}

