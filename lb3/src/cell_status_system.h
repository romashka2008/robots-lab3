#ifndef CELL_STATUS_SYSTEM_H_
#define CELL_STATUS_SYSTEM_H_

#include <memory>
#include <random>

#include "field.h"
#include "game_types.h"
#include "position.h"
#include "robot.h"
#include "status.h"

class CellStatusSystem {
public:
	explicit CellStatusSystem(Field& field);

	void ApplyTo(Robot& robot, const Position& position);
	void ApplyRandomTo(Robot& robot);

private:
	friend class SaveStorage;

	std::unique_ptr<Status> CreateStatus(StatusType type) const;

	Field& field_;
	std::mt19937 random_engine_;
};

#endif
