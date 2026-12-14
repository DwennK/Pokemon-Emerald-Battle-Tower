#ifndef EBT_BATTLE_BRIDGE_H
#define EBT_BATTLE_BRIDGE_H

#include "ebt/preview.h"

/* All inputs are copied by value across engine heap resets. */
struct EbtBattleRequest {
    uint32_t encounterId;
    uint16_t opponentId, arenaId, dataVersion;
    uint8_t ruleId, aiProfile;
    struct EbtSlot player[EBT_ACTIVE], opponent[EBT_ACTIVE];
};

enum EbtOutcome { EBT_INVALID, EBT_WIN, EBT_LOSS, EBT_DRAW, EBT_FORFEIT };

struct EbtBattleResult {
    uint32_t encounterId;
    uint16_t turns;
    uint8_t outcome, playerFaints;
};

#endif
