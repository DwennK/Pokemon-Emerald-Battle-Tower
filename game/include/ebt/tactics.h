#ifndef EBT_TACTICS_H
#define EBT_TACTICS_H
#include "ebt/strategy.h"

/* Standalone evaluator. No engine globals, RNG, hidden party or input. */
struct EbtPiece {
    uint32_t status, effects, field;
    uint16_t species, gear, stats[6]; /* projected stats on the public side */
    uint8_t level, types[2], ability, bar; /* 48 px */
    uint8_t stages[8];
};

struct EbtOption {
    uint16_t move;
    uint8_t power, type, accuracy, pp;
    int8_t priority;
};

struct EbtSituation {
    struct EbtPiece own[3], foe;
    struct EbtOption moves[3][4], observed[4];
    struct EbtPublicTeam preview;
    uint8_t memory[6]; /* bits 0/1: seen/fainted */
    uint8_t knownAbility[6];
    uint16_t weather, ourSide, theirSide, last, lastOwn;
    uint8_t active, tier, style, rematch, turn, entry, blocked;
    uint8_t wish, reflect, guardUses, hazards, theirHazards, opposingLeft;
    uint8_t perish, trapped, fatigue, disabled, history;
};

struct EbtPlan {
    uint8_t move, reserve;
    int16_t score, advantage;
};

void EbtThink(const struct EbtSituation *field, uint8_t forced, struct EbtPlan *plan);
#endif
