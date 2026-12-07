#ifndef OVERLOAD_STATUS_H_
#define OVERLOAD_STATUS_H_

#include "status.h"

class OverloadStatus : public Status {
public:
	OverloadStatus();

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
	bool is_active_;
};

#endif
