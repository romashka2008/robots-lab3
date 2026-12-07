#include "cell.h"

Cell::Cell() : is_passable_(true) {}

bool Cell::IsPassable() const {
	return is_passable_;
}

void Cell::SetPassable(bool is_passable) {
	is_passable_ = is_passable;
}

const std::vector<StatusType>& Cell::statuses() const {
	return statuses_;
}

void Cell::AddStatus(StatusType status) {
	statuses_.push_back(status);
}

void Cell::RemoveStatus(int index) {
	if (index < 0 || index >= static_cast<int>(statuses_.size())) {
		return;
	}
	statuses_.erase(statuses_.begin() + index);
}
