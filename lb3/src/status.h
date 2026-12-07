#ifndef STATUS_H_
#define STATUS_H_

#include "game_types.h"

class Robot;

class Status {
public:
	virtual ~Status() = default;

	virtual StatusType type() const = 0;
	virtual int value() const = 0;
	virtual void Stack(int value) = 0;

	virtual bool BlocksMovement() const = 0;
	virtual bool BlocksAbilities() const = 0;
	virtual int Absorb(int damage) = 0;
	virtual void OnAbilityAttempt() = 0;
	virtual void OnTurnEnd(Robot& robot) = 0;
	virtual bool IsExpired() const = 0;
};

#endif
