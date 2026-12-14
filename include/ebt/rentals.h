#ifndef EBT_RENTALS_H
#define EBT_RENTALS_H

#include "ebt/competition.h"

enum EbtStat { EBT_HP, EBT_ATK, EBT_DEF, EBT_SPEED, EBT_SP_ATK, EBT_SP_DEF, EBT_STATS };

struct EbtSet {
    uint16_t id, speciesId, moves[4];
    uint32_t personality;
    uint8_t ruleId, level, nature, abilitySlot;
    uint8_t iv[EBT_STATS], ev[EBT_STATS];
};

struct EbtOpponent {
    uint16_t id, appearanceId, dialogueId, strategyId;
    uint8_t aiProfile;
    struct EbtRoster fixed;
};

#endif
