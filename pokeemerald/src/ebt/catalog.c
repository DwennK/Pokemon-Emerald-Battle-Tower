#include "global.h"
#include "ebt_game.h"
#include "constants/moves.h"
#include "data.h"
#include "pokemon.h"
#include "string_util.h"
#include "text.h"
#include "../data/ebt/catalog.h"
#include "../data/ebt/lexicon.h"

const u8 *EbtText(u16 id)
{
    return sText[id][EBT_LANGUAGE];
}

const u8 *EbtName(u16 species)
{
    if (!species || species >= ARRAY_COUNT(sSpecies) || !sSpecies[species][0][0])
        return L(DASH);
    return sSpecies[species][EBT_LANGUAGE];
}

const u8 *EbtItemName(u16 item)
{
    if (item >= ARRAY_COUNT(sItems) || !sItems[item][0][0])
        return L(DASH);
    return sItems[item][EBT_LANGUAGE];
}

const u8 *EbtItemTip(u16 item)
{
    return sItemTips[item][EBT_LANGUAGE];
}

const u8 *EbtMoveName(u16 move)
{
    if (!move)
        return L(DASH);
    if (move >= ARRAY_COUNT(sMoveNames) || !sMoveNames[move][0][0])
        return move < MOVES_COUNT ? gMoveNames[move] : L(DASH);
    return sMoveNames[move][EBT_LANGUAGE];
}

const u8 *EbtMoveTip(u16 move)
{
    if (!move || move >= ARRAY_COUNT(sMoveTips) || !sMoveTips[move][0][0])
        return L(DASH);
    return sMoveTips[move][EBT_LANGUAGE];
}

const u8 *EbtAbilityName(u8 ability)
{
    return sAbilityNames[ability][EBT_LANGUAGE];
}

const u8 *EbtAbilityTip(u8 ability)
{
    return sAbilityTips[ability][EBT_LANGUAGE];
}

const u8 *EbtNature(u8 nature)
{
    return sNatures[nature][EBT_LANGUAGE];
}

const u8 *EbtType(u8 type)
{
    return type < ARRAY_COUNT(sTypes) ? sTypes[type][EBT_LANGUAGE] : L(DASH);
}

const u8 *EbtRuleName(u8 rule)
{
    return sRules[rule][EBT_LANGUAGE];
}

static u16 HiddenBits(const struct EbtSet *set, u8 shift)
{
    u16 result = 0;
    u8 i;
    for (i = 0; i < EBT_STATS; i++)
        result |= ((set->iv[i] >> shift) & 1) << i;
    return result;
}

u8 EbtMoveType(const struct EbtSet *set, u16 move)
{
    u8 type;
    if (move != MOVE_HIDDEN_POWER)
        return gBattleMoves[move].type;
    type = HiddenBits(set, 0) * 15 / 63 + 1;
    return type >= TYPE_MYSTERY ? type + 1 : type;
}

u8 EbtMovePower(const struct EbtSet *set, u16 move)
{
    if (move == MOVE_HIDDEN_POWER)
        return HiddenBits(set, 1) * 40 / 63 + 30;
    if (move == MOVE_RETURN)
        return 102;
    return gBattleMoves[move].power;
}

void EbtVisible(const struct EbtRoster *group, struct EbtPublicTeam *team)
{
    u8 i;
    for (i = 0; i < EBT_ROSTER; i++)
    {
        const struct EbtSet *s = EbtGetSet(group->slots[i].setId);
        struct EbtVisibleMember *m = &team->members[i];
        m->speciesId = s->speciesId;
        m->itemId = group->slots[i].itemId;
        m->level = s->level;
        m->types[0] = gSpeciesInfo[s->speciesId].types[0];
        m->types[1] = gSpeciesInfo[s->speciesId].types[1];
    }
}
