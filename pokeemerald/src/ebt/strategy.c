#include "ebt/strategy.h"
#include "constants/pokemon.h"
#include "constants/items.h"
#include "constants/abilities.h"
#include "../data/ebt/chart.h"

// Four units is neutral. The chart comes from the game's Gen III matchup table.
uint8_t EbtEffect(uint8_t type, const uint8_t *defense)
{
    uint8_t scale;
    if (type >= 18 || defense[0] >= 18 || defense[1] >= 18)
        return 4;
    scale = sChart[type][defense[0]];
    if (defense[0] != defense[1])
        scale = scale * sChart[type][defense[1]] / 4;
    return scale;
}

uint8_t EbtTypeScale(uint8_t type, const uint8_t *defense, uint8_t ability)
{
    uint8_t value = EbtEffect(type, defense);
    if ((type == TYPE_GROUND && ability == ABILITY_LEVITATE)
     || (type == TYPE_ELECTRIC && ability == ABILITY_VOLT_ABSORB)
     || (type == TYPE_WATER && ability == ABILITY_WATER_ABSORB)
     || (type == TYPE_FIRE && ability == ABILITY_FLASH_FIRE)
     || (value <= 4 && ability == ABILITY_WONDER_GUARD))
        return 0;
    if ((type == TYPE_ICE || type == TYPE_FIRE) && ability == ABILITY_THICK_FAT)
        value /= 2;
    return value;
}

static int Coverage(const struct EbtChoices *cpu, unsigned slot, const struct EbtVisibleMember *foe, unsigned index)
{
    const struct EbtCoverage *options = &cpu->options[slot];
    const struct EbtVisibleMember *mon = &cpu->own.members[slot];
    const struct EbtProfile *threat = &cpu->publicFoe[index];
    unsigned i;
    int score = 0;
    for (i = 0; i < 4; i++)
    {
        unsigned type = options->types[i];
        unsigned value = options->power[i] * EbtTypeScale(type,foe->types,cpu->skill>=2 ? threat->ability : 0);
        if (mon->types[0] == type || mon->types[1] == type)
            value += value / 2;
        if (cpu->skill >= 3)
        {
            unsigned attack = type < TYPE_MYSTERY ? options->self.physical : options->self.special;
            if (type < TYPE_MYSTERY && mon->itemId == ITEM_CHOICE_BAND)
                attack += attack/2;
            value = value * (attack+120) / 210;
        }
        if ((int)value > score)
            score = value;
    }
    return score / 16;
}

static int Threat(const struct EbtVisibleMember *foe, const struct EbtVisibleMember *own, unsigned ability)
{
    int a = EbtTypeScale(foe->types[0], own->types, ability);
    int b = EbtTypeScale(foe->types[1], own->types, ability);
    return a > b ? a : b;
}

static int Style(const struct EbtChoices *cpu, const struct EbtCoverage *kit)
{
    unsigned tags = kit->traits;
    switch (cpu->style)
    {
    case EBT_RAIN: return (tags & EBT_SWIM ? 110 : 0) + (tags & EBT_WET ? 60 : 0);
    case EBT_SUN: return (tags & EBT_GROW ? 110 : 0) + (tags & EBT_DRY ? 60 : 0);
    case EBT_RELAY: return tags & EBT_PASS ? 160 : 0;
    case EBT_WALL: return kit->self.bulk / 2 + (tags & EBT_HEAL ? 54 : 0);
    case EBT_TRICK: return tags & EBT_TRAP ? 125 : 0;
    case EBT_STATUS: return tags & (EBT_SPEED_CONTROL|EBT_SLEEP|EBT_HAZARD) ? 70 : 0;
    case EBT_SAND: return kit->self.ability == ABILITY_SAND_STREAM ? 160 : tags & EBT_HAZARD ? 60 : 0;
    case EBT_BURST: return tags & EBT_BOOM ? 88 : 0;
    case EBT_FROST: return tags & EBT_COLD ? 60 : 0;
    case EBT_PRESSURE: return tags & (EBT_WALLBREAK|EBT_PHAZE) ? 55 : 0;
    case EBT_PIVOT: return tags & (EBT_SPEED_CONTROL|EBT_HEAL) ? 65 : 0;
    default: return kit->speed / 3;
    }
}

// Encourage a plan with a setter, a beneficiary and an answer to a bad
// matchup. Do not select three setters simply because each looks useful.
static int Plan(const struct EbtChoices *cpu, unsigned mask)
{
    unsigned i, tags = 0, pass = 0, setters = 0, receivers = 0;
    int value = 0;
    for (i = 0; i < 6; i++)
    {
        const struct EbtCoverage *option = &cpu->options[i];
        if (!(mask & (1u << i)))
            continue;
        tags |= option->traits;
        if (option->traits & EBT_PASS)
            pass++;
        else if (option->traits & EBT_RECEIVE)
            receivers++;
        if (option->traits & (EBT_WET | EBT_DRY))
            setters++;
        value += Style(cpu,option);
        if (cpu->skill >= 3)
            value += option->self.bulk/3;
    }
    if (tags & EBT_WET && tags & EBT_SWIM)
        value += cpu->style == EBT_RAIN ? 145 : 65;
    if (tags & EBT_DRY && tags & EBT_GROW)
        value += cpu->style == EBT_SUN ? 145 : 65;
    if (tags & EBT_WET && tags & EBT_DRY)
        value -= 67;
    if (setters == 3)
        value -= 70;
    if (tags & EBT_PHAZE && tags & EBT_HAZARD)
        value += 97;
    if (pass)
        value += !receivers ? -240 : pass > 1 ? -75 : cpu->style == EBT_RELAY ? 200 : 80;
    return value;
}

static int Opening(const struct EbtChoices *cpu, const struct EbtCoverage *kit)
{
    unsigned t = kit->traits;
    int value = kit->speed / 3 + kit->support * 10;
    if (cpu->skill >= 2)
    {
        if (t & EBT_HAZARD)
            value += 23;
        if (t & EBT_SLEEP)
            value += 22;
        if (t & EBT_AUTO)
            value += 18;
        if (((t & EBT_WET) && cpu->style == EBT_RAIN) || ((t & EBT_DRY) && cpu->style == EBT_SUN))
            value += 40;
        if ((t & EBT_PASS) && cpu->style == EBT_RELAY)
            value += 100;
    }
    return value;
}

uint8_t EbtDecideOrder(const struct EbtChoices *cpu, const struct EbtPublicTeam *opponent, struct EbtOrder *out)
{
    uint8_t levels[6];
    int16_t match[6][6];
    int16_t lead[6];
    uint8_t safe[6] = {0};
    unsigned t, i, j;
    int best = -30000;
    uint32_t legal;
    for (i = 0; i < 6; i++)
    {
        const struct EbtCoverage *kit = &cpu->options[i];
        const struct EbtVisibleMember *mon = &cpu->own.members[i];
        levels[i] = mon->level;
        lead[i] = Opening(cpu,kit) - (int)i * 3;
        for (j = 0; j < 6; j++)
        {
            const struct EbtVisibleMember *foe = &opponent->members[j];
            const struct EbtProfile *risk = &cpu->publicFoe[j];
            int danger = Threat(foe,mon,cpu->skill>=2 ? kit->self.ability : 0);
            int value = Coverage(cpu,i,foe,j) - 4*danger + 2*(mon->level - foe->level);
            if (danger <= 4)
                safe[j] |= 1u << i;
            if (cpu->skill >= 3)
            {
                if (kit->speed > risk->pace)
                    value += 7;
                if (foe->itemId == ITEM_CHOICE_BAND && kit->self.bulk < 80 && danger>=4)
                    value -= 8;
                if (!foe->itemId)
                    value += 3;
                if (cpu->skill >= 4 && (kit->traits & EBT_TRAP))
                {
                    if (kit->self.ability == ABILITY_MAGNET_PULL
                        && (foe->types[0]==TYPE_STEEL || foe->types[1]==TYPE_STEEL))
                        value += 30;
                    if (kit->self.ability == ABILITY_SHADOW_TAG)
                        value += 17;
                }
            }
            match[i][j] = value;
            lead[i] += value / 4;
        }
    }
    legal = EbtTriplesForLevels(levels, cpu->cap, 0);
    for (t = 0; t < 20; t++)
    {
        int score = 0;
        unsigned head = 6;
        unsigned n = 0;
        uint8_t mask = ebtTriples[t];
        if (!(legal & (1u << t)))
            continue;
        if (cpu->skill>=2)
            score = Plan(cpu,mask);
        for (i = 0; i < 6; i++)
        {
            if (!(mask & (1u << i)))
                continue;
            if (head == 6 || (cpu->skill && lead[i] > lead[head]))
                head = i;
            score += cpu->options[i].support * (cpu->style == EBT_STATUS ? 30 : 8);
            score += cpu->options[i].speed / (cpu->style == EBT_RUSH ? 3 : 8);
            score -= (int)i * (6 - cpu->skill);
        }
        for (j = 0; j < 6; j++)
        {
            int bestMatch = -200, second = -200;
            for (i = 0; i < 6; i++)
            {
                if (!(mask & (1u << i)))
                    continue;
                if (match[i][j] > bestMatch)
                {
                    second = bestMatch;
                    bestMatch = match[i][j];
                }
                else if (match[i][j] > second)
                    second = match[i][j];
                score += match[i][j] / 5;
            }
            score += bestMatch * (cpu->skill >= 3 ? 2 : 1);
            if (!(safe[j] & mask) && cpu->skill >= 3)
                score -= 50;
            if (cpu->skill >= 4 && second < 0)
                score += second / 2;
            if (cpu->skill == 5 && bestMatch < 10)
                score -= cpu->night ? 100 : 55;
        }
        if (score <= best)
            continue;
        best = score;
        out->indices[n++] = head;
        for (i = 0; i < 6; i++)
            if ((mask & (1u << i)) && i != head)
                out->indices[n++] = i;
        if (!cpu->skill)
            break;
    }
    return legal != 0;
}
