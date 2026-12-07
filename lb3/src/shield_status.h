#ifndef SHIELD_STATUS_H_
#define SHIELD_STATUS_H_

#include "status.h"

class ShieldStatus : public Status {
public:
	explicit ShieldStatus(int amount);

	StatusType type() const override;
	int value() const override;
	void Stack(int value) override;

	bool BlocksMovement() const override;
	bool BlocksAbilities() const override;
	int Absorb(int damage) override;
	void OnAbilityAttempt() override;
	void OnTurnEnd(Robot& robot) override;
	bool IsExpired() const override;

private:
	int amount_;
};

#endif
