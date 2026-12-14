#ifndef GUARD_EBT_LANGUAGE_H
#define GUARD_EBT_LANGUAGE_H
#include "ebt_event.h"

// Pairs contain addresses, not text identifiers copied out of the game.
struct EbtTranslation
{
    const u8 *source;
    const u8 *fr;
};

const u8 *EbtTranslationFor(const u8 *src, const struct EbtTranslation *pairs, unsigned count);
void EbtWrapMessage(u8 *line, u16 limit);
const u8 *EbtPartyLabel(const u8 *text);
const u8 *EbtShortAbility(u8 id);
void EbtCopyHeldItem(u16 item, u8 *dst);
void EbtCopySpecies(u8 *dst, u16 species);
const u8 *EbtBattleMove(u16 move);
const u8 *EbtBattleType(u8 type);
const u8 *EbtBattleAbility(u8 id);
struct CompressedSpriteSheet;
bool8 EbtFrenchBattle(void);
void EbtSummaryBadges(void);
void EbtLoadBadgeSheet(const struct CompressedSpriteSheet *sheet, bool8 types);
void EbtPartyPV(u8 *tiles);
const u8 *EbtHealthBadge(u8 id, const u8 *fallback);
#endif
