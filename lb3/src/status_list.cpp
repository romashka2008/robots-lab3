#include "status_list.h"

#include <utility>

void StatusList::Add(std::unique_ptr<Status> status) {
	RemoveExpired();
	for (const std::unique_ptr<Status>& existing : statuses_) {
		if (existing->type() == status->type()) {
			existing->Stack(status->value());
			return;
		}
	}
	statuses_.push_back(std::move(status));
}

bool StatusList::IsMovementBlocked() const {
	for (const std::unique_ptr<Status>& status : statuses_) {
		if (status->BlocksMovement()) {
			return true;
		}
	}
	return false;
}

bool StatusList::TryUseAbility() {
	bool is_blocked = false;
	for (const std::unique_ptr<Status>& status : statuses_) {
		if (status->BlocksAbilities()) {
			status->OnAbilityAttempt();
			is_blocked = true;
		}
	}
	RemoveExpired();
	return !is_blocked;
}

int StatusList::Absorb(int damage) {
	for (const std::unique_ptr<Status>& status : statuses_) {
		damage = status->Absorb(damage);
	}
	return damage;
}

void StatusList::EndTurn(Robot& robot) {
	for (const std::unique_ptr<Status>& status : statuses_) {
		status->OnTurnEnd(robot);
	}
	RemoveExpired();
}

const std::vector<std::unique_ptr<Status>>& StatusList::statuses() const {
	return statuses_;
}

void StatusList::RemoveExpired() {
	std::size_t index = 0;
	while (index < statuses_.size()) {
		if (statuses_[index]->IsExpired()) {
			statuses_.erase(statuses_.begin() + index);
		} else {
			++index;
		}
	}
}
