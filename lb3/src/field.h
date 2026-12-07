#ifndef FIELD_H_
#define FIELD_H_

#include <vector>

#include "cell.h"
#include "game_types.h"
#include "position.h"

class Field {
public:
	Field(int width, int height);

	int width() const;
	int height() const;

	bool Contains(const Position& position) const;
	bool IsPassable(const Position& position) const;
	void SetPassable(const Position& position, bool is_passable);

	std::vector<StatusType> StatusesAt(const Position& position) const;
	void AddStatus(const Position& position, StatusType status);
	void RemoveStatus(const Position& position, int index);

private:
	void ValidateSize(int size) const;

	int width_;
	int height_;
	std::vector<std::vector<Cell>> cells_;
};

#endif
