#ifndef SLOW_STATUS_H_
#define SLOW_STATUS_H_

#include "status.h"

class SlowStatus : public Status {
public:
	explicit SlowStatus(int turns);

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
	friend class SaveStorage;

	int turns_;
	bool is_new_;
};

#endif
