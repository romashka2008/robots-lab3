#ifndef CELL_H_
#define CELL_H_

#include <vector>

#include "game_types.h"

class Cell {
public:
	Cell();

	bool IsPassable() const;
	void SetPassable(bool is_passable);

	const std::vector<StatusType>& statuses() const;
	void AddStatus(StatusType status);
	void RemoveStatus(int index);

private:
	bool is_passable_;
	std::vector<StatusType> statuses_;
};

#endif
