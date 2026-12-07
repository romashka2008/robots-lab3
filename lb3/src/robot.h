#ifndef ROBOT_H_
#define ROBOT_H_

#include "ability_set.h"
#include "bounded_value.h"
#include "game_types.h"
#include "status_list.h"

class Robot {
public:
	Robot(Faction faction, int max_health, int attack, int max_energy,
			int healing_power, int energy_regeneration);

	Faction faction() const;
	int health() const;
	int max_health() const;
	int energy() const;
	int max_energy() const;
	int attack() const;
	int healing_power() const;
	int experience() const;
	int experience_threshold() const;
	int rank() const;

	bool IsAlive() const;
	bool IsAllyOf(const Robot& other) const;

	AbilitySet& abilities();
	const AbilitySet& abilities() const;
	StatusList& statuses();
	const StatusList& statuses() const;

	void SetAttack(int attack);
	void SetHealingPower(int healing_power);
	void TakeDamage(int amount);
	void Heal(int amount);
	bool TrySpendEnergy(int amount);
	void EndTurn();
	void ResetForNextLevel(bool keep_statuses = false);
	void GainExperience(int amount);
	void SetInitialRank(int rank);
	void DealDamage(Robot& target, int damage);
	bool InteractWith(Robot& other);

private:
	friend class SaveStorage;

	void RankUp();
	int GrowthOf(int value) const;

	Faction faction_;
	BoundedValue health_;
	BoundedValue energy_;
	BoundedValue experience_;
	int attack_;
	int healing_power_;
	int energy_regeneration_;
	int rank_;
	AbilitySet abilities_;
	StatusList statuses_;
};

#endif
