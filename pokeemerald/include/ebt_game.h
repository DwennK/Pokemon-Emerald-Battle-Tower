#ifndef GUARD_EBT_GAME_H
#define GUARD_EBT_GAME_H

#include "ebt.h"
#include "ebt/selection.h"
#include "../src/data/ebt/strings.h"

#define EBT_OT 0x45425401
#define EBT_ID(rule, number) (((rule) - 1) * EBT_DEX + (number))
#define EBT_NUMBER(id) (((id) - 1) % EBT_DEX + 1)
#define L(key) EbtText(ET_##key)

extern const u16 gEbtIndex[3][EBT_DEX];
extern const u16 gEbtSpecies[EBT_DEX+1];

const u8 *EbtText(u16 id);
const u8 *EbtName(u16 species);
const u8 *EbtItemName(u16 item);
const u8 *EbtItemTip(u16 item);
const u8 *EbtMoveName(u16 move);
const u8 *EbtMoveTip(u16 move);
const u8 *EbtAbilityName(u8 ability);
const u8 *EbtAbilityTip(u8 ability);
const u8 *EbtNature(u8 nature);
const u8 *EbtType(u8 type);
const u8 *EbtRuleName(u8 rule);
u8 EbtMoveType(const struct EbtSet *set, u16 move);
u8 EbtMovePower(const struct EbtSet *set, u16 move);
bool8 EbtCreateMon(struct Pokemon *mon, u16 id, u16 item);
void EbtVisible(const struct EbtRoster *group, struct EbtPublicTeam *team);
void EbtOpenRental(void);
void EbtOpenGear(void);
void EbtResetDrafts(void);

#endif
