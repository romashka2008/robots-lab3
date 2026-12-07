#ifndef POSITION_H_
#define POSITION_H_

#include "game_types.h"

class Position {
public:
	Position(int x, int y);

	int x() const;
	int y() const;

	bool operator==(const Position& other) const;
	int DistanceTo(const Position& other) const;
	int RangeTo(const Position& other) const;
	Position Shifted(Direction direction) const;

private:
	int x_;
	int y_;
};

#endif
