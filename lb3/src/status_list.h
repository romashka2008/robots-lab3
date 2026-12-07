#ifndef STATUS_LIST_H_
#define STATUS_LIST_H_

#include <memory>
#include <vector>

#include "status.h"

class Robot;

class StatusList {
public:
	void Add(std::unique_ptr<Status> status);

	bool IsMovementBlocked() const;
	bool TryUseAbility();
	int Absorb(int damage);
	void EndTurn(Robot& robot);

	const std::vector<std::unique_ptr<Status>>& statuses() const;

private:
	void RemoveExpired();

	std::vector<std::unique_ptr<Status>> statuses_;
};

#endif
