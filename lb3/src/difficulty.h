#ifndef DIFFICULTY_H_
#define DIFFICULTY_H_

class Difficulty {
public:
	enum Modifier {
		kOneAbility = 1,
		kRandomStatus = 2,
		kKeepStatuses = 4,
		kNoUpgrades = 8
	};

	Difficulty() = default;
	explicit Difficulty(int level);
	Difficulty(int level, int modifiers) : level_(level), modifiers_(modifiers) {}

	int level() const { return level_; }
	int modifiers() const { return modifiers_; }
	int EnemyRankBonus() const { return level_; }
	bool Has(Modifier modifier) const { return (modifiers_ & modifier) != 0; }

private:
	int level_ = 0;
	int modifiers_ = 0;
};

#endif
