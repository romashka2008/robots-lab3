#include "position.h"

#include <algorithm>
#include <cstdlib>

Position::Position(int x, int y) : x_(x), y_(y) {}

int Position::x() const {
	return x_;
}

int Position::y() const {
	return y_;
}

bool Position::operator==(const Position& other) const {
	return x_ == other.x_ && y_ == other.y_;
}

int Position::DistanceTo(const Position& other) const {
	return std::abs(x_ - other.x_) + std::abs(y_ - other.y_);
}

int Position::RangeTo(const Position& other) const {
	return std::max(std::abs(x_ - other.x_), std::abs(y_ - other.y_));
}

Position Position::Shifted(Direction direction) const {
	switch (direction) {
		case Direction::kUp:
			return Position(x_, y_ - 1);
		case Direction::kDown:
			return Position(x_, y_ + 1);
		case Direction::kLeft:
			return Position(x_ - 1, y_);
		case Direction::kRight:
			return Position(x_ + 1, y_);
	}
	return *this;
}
