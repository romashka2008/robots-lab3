#include "field.h"

#include <stdexcept>

namespace {

const int kMinFieldSize = 10;
const int kMaxFieldSize = 20;

}

Field::Field(int width, int height) : width_(width), height_(height) {
	ValidateSize(width);
	ValidateSize(height);
	cells_.assign(height_, std::vector<Cell>(width_));
}

int Field::width() const {
	return width_;
}

int Field::height() const {
	return height_;
}

bool Field::Contains(const Position& position) const {
	return position.x() >= 0 && position.x() < width_ &&
			position.y() >= 0 && position.y() < height_;
}

bool Field::IsPassable(const Position& position) const {
	if (!Contains(position)) {
		return false;
	}
	const Cell& cell = cells_[position.y()][position.x()];
	return cell.IsPassable();
}

void Field::SetPassable(const Position& position, bool is_passable) {
	if (!Contains(position)) {
		return;
	}
	cells_[position.y()][position.x()].SetPassable(is_passable);
}

std::vector<StatusType> Field::StatusesAt(const Position& position) const {
	if (!Contains(position)) {
		return std::vector<StatusType>();
	}
	return cells_[position.y()][position.x()].statuses();
}

void Field::AddStatus(const Position& position, StatusType status) {
	if (!Contains(position)) {
		return;
	}
	cells_[position.y()][position.x()].AddStatus(status);
}

void Field::RemoveStatus(const Position& position, int index) {
	if (!Contains(position)) {
		return;
	}
	cells_[position.y()][position.x()].RemoveStatus(index);
}

void Field::ValidateSize(int size) const {
	if (size < kMinFieldSize || size > kMaxFieldSize) {
		throw std::invalid_argument("Field size must be from 10 to 20");
	}
}
