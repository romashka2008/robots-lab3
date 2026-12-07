#ifndef SAVE_STORAGE_H_
#define SAVE_STORAGE_H_

#include <iosfwd>
#include "game_session.h"

class SaveStorage {
public:
	std::unique_ptr<GameSession> CreateGame(int mode) const;
	void Save(const GameSession& game) const;
	std::unique_ptr<GameSession> Load() const;

private:
	int ReadInt(std::istream& input, int minimum, int maximum) const;
	void WriteRobot(std::ostream& output, const Robot& robot, const Position& position) const;
	void ReadRobot(std::istream& input, GameSession& game) const;
};

#endif
