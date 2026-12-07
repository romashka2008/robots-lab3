#include "bounded_value.h"

#include <algorithm>
#include <stdexcept>

BoundedValue::BoundedValue(int current, int maximum)
		: current_(current), maximum_(maximum) {
	if (maximum <= 0 || current < 0 || current > maximum) {
		throw std::invalid_argument("Value must be between 0 and a positive maximum");
	}
}

int BoundedValue::current() const {
	return current_;
}

int BoundedValue::maximum() const {
	return maximum_;
}

bool BoundedValue::IsEmpty() const {
	return current_ == 0;
}

bool BoundedValue::IsFull() const {
	return current_ == maximum_;
}

void BoundedValue::Increase(int amount) {
	SetCurrent(current_ + amount);
}

void BoundedValue::Decrease(int amount) {
	SetCurrent(current_ - amount);
}

void BoundedValue::Clear() {
	current_ = 0;
}

void BoundedValue::SetMaximum(int new_maximum) {
	new_maximum = std::max(1, new_maximum);
	current_ = static_cast<int>(1LL * current_ * new_maximum / maximum_);
	maximum_ = new_maximum;
}

void BoundedValue::SetCurrent(int value) {
	if (value > maximum_) {
		value = maximum_;
	}
	if (value < 0) {
		value = 0;
	}
	current_ = value;
}
