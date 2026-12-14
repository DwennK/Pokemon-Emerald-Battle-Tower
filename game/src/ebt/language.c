#include "global.h"
#include "ebt_language.h"
#include "battle.h"
#include "data.h"
#include "pokemon.h"
#include "fonts.h"
#include "item.h"
#include "string_util.h"
#include "strings.h"
#include "../data/ebt/party_fr.h"
#include "constants/characters.h"
#include "constants/moves.h"

const u8 *EbtTranslationFor(const u8 *src, const struct EbtTranslation *pairs, unsigned count)
{
    unsigned i;
    // The engine also passes writable buffers containing already expanded text.
    if ((u32)src < 0x08000000 || !EbtInBattle() || EBT_LANGUAGE)
        return src;
    for (i = 0; i < count; i++)
        if (pairs[i].source == src)
            return pairs[i].fr;
    return src;
}

const u8 *EbtPartyLabel(const u8 *text)
{
    return EbtTranslationFor(text, sEbtPartyPairs, ARRAY_COUNT(sEbtPartyPairs));
}

const u8 *EbtShortAbility(u8 id)
{
    return sBriefAbility[id][EBT_LANGUAGE];
}

const u8 *EbtBattleMove(u16 move)
{
    if (move >= MOVES_COUNT)
        move = MOVE_NONE;
    return EbtInBattle() && move != MOVE_NONE ? EbtMoveName(move) : gMoveNames[move];
}

const u8 *EbtBattleType(u8 type)
{
    return EbtInBattle() ? EbtType(type) : gTypeNames[type];
}

const u8 *EbtBattleAbility(u8 id)
{
    return EbtInBattle() ? EbtAbilityName(id) : gAbilityNames[id];
}

void EbtCopyHeldItem(u16 item, u8 *dst)
{
    if (EbtInBattle() && EbtGetGear(item))
        StringCopy(dst, EbtItemName(item));
    else
        CopyItemName(item, dst);
}

void EbtCopySpecies(u8 *dst, u16 species)
{
    if (EbtInBattle())
        StringCopy(dst, EbtName(species));
    else
        GetSpeciesName(dst, species);
}

// The native message box is 26 tiles wide. Reserve the final 8 pixels for
// the prompt. Replace spaces in place; never expand the 300-byte buffer.
// Keep authored pauses and page breaks. Additional lines scroll normally.
void EbtWrapMessage(u8 *line, u16 limit)
{
    u8 *space = NULL;
    unsigned pixels = 0;
    bool8 second = FALSE;
    for (; *line != EOS; line++)
    {
        u8 c = *line;
        if (c == EXT_CTRL_CODE_BEGIN)
        {
            line += GetExtCtrlCodeLength(line[1]);
            continue;
        }
        if (c == CHAR_NEWLINE || c == CHAR_PROMPT_CLEAR || c == CHAR_PROMPT_SCROLL)
        {
            if (second && c == CHAR_NEWLINE)
                *line = CHAR_PROMPT_SCROLL;
            second = c != CHAR_PROMPT_CLEAR;
            pixels = 0;
            space = NULL;
            continue;
        }
        if (c == CHAR_SPACE)
            space = line;
        pixels += gFontNormalLatinGlyphWidths[c];
        if (pixels > limit && space)
        {
            *space = second ? CHAR_PROMPT_SCROLL : CHAR_NEWLINE;
            second = TRUE;
            line = space;
            pixels = 0;
            space = NULL;
        }
    }
}
