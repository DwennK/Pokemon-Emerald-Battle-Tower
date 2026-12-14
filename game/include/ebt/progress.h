#ifndef EBT_PROGRESS_H
#define EBT_PROGRESS_H
#include "ebt/battle_bridge.h"
enum EbtStep { EBT_STEP_ERROR, EBT_STEP_NEXT, EBT_STEP_RETRY, EBT_STEP_AWARD, EBT_STEP_END };

uint8_t EbtAccount(struct EbtRun *run, const struct EbtBattleResult *result, uint8_t length);
uint8_t EbtAdvance(struct EbtRun *run, const struct EbtBattleResult *result, uint8_t length);
uint8_t EbtRematch(struct EbtRun *run, const struct EbtBattleResult *result);
#endif
