#ifndef GAME_TYPES_H_
#define GAME_TYPES_H_

enum Faction {
	kPlayer,
	kEnemy
};

enum Direction {
	kUp,
	kDown,
	kLeft,
	kRight
};

enum Command {
	kMoveUp,
	kMoveDown,
	kMoveLeft,
	kMoveRight,
	kSkipTurn,
	kUseAbility,
	kQuit,
	kSave,
	kLoad,
	kDisplayMode,
	kUnknown
};

enum AbilityType {
	kSplashStrike,
	kLongStrike,
	kHeal,
	kTeleport
};

enum StatusType {
	kSlow,
	kOverload,
	kBurn,
	kShield
};

enum AbilityResult {
	kSuccess,
	kNotLearned,
	kOverloaded,
	kNoEnergy,
	kInvalidTarget,
	kAbilityLimit
};

#endif
