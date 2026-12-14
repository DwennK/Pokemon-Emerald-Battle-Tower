#include "ebt/selection.h"

// Bits refer to the six displayed positions. A mask never changes their order.
const uint8_t ebtTriples[20] = {7, 11, 13, 14, 19, 21, 22, 25, 26, 28,
                               35, 37, 38, 41, 42, 44, 49, 50, 52, 56};

const struct EbtSet *EbtGetSet(uint16_t id)
{
    if (!id || id > EBT_SET_MAX || ebtSets[id].id != id)
        return 0;
    return &ebtSets[id];
}

const struct EbtEquipment *EbtGetGear(uint16_t item)
{
    unsigned i;
    for (i = 0; i < ebtGearCount; i++)
        if (ebtGear[i].item == item)
            return &ebtGear[i];
    return 0;
}

uint8_t EbtAllowed(uint16_t item, uint16_t species)
{
    const struct EbtEquipment *g = EbtGetGear(item);
    return g && species && (!g->allowed[0] || species == g->allowed[0] || species == g->allowed[1]);
}

uint8_t EbtItemOwner(const struct EbtRoster *group, uint16_t item)
{
    unsigned i;
    if (item)
        for (i = 0; i < EBT_ROSTER; i++)
            if (group->slots[i].itemId == item)
                return i;
    return EBT_ROSTER;
}

uint8_t EbtMember(const struct EbtRoster *group, uint16_t setId)
{
    unsigned i;
    if (setId)
        for (i = 0; i < EBT_ROSTER; i++)
            if (group->slots[i].setId == setId)
                return i;
    return EBT_ROSTER;
}

uint32_t EbtTriplesForLevels(const uint8_t *levels, uint8_t cap, uint8_t required)
{
    uint32_t mask = 0;
    unsigned i, j;
    for (i = 0; i < 20; i++)
    {
        unsigned triple = ebtTriples[i];
        unsigned total = 0;
        if ((triple & required) != required)
            continue;
        for (j = 0; j < EBT_ROSTER; j++)
            if (triple & (1u << j))
                total += levels[j];
        if (!cap || total <= cap)
            mask |= 1u << i;
    }
    return mask;
}

uint32_t EbtTrioMask(const struct EbtRoster *group, uint8_t rule, uint8_t required)
{
    const struct EbtRule *r = EbtFindRule(rule);
    uint8_t levels[EBT_ROSTER];
    unsigned i;
    if (!r)
        return 0;
    for (i = 0; i < EBT_ROSTER; i++)
    {
        const struct EbtSet *s = EbtGetSet(group->slots[i].setId);
        if (!s || s->ruleId != rule)
            return 0;
        levels[i] = s->level;
    }
    return EbtTriplesForLevels(levels, r->levelSumLimit, required);
}

uint8_t EbtCheckGroup(const struct EbtRoster *group, uint8_t rule, uint8_t requireFull)
{
    const struct EbtRule *r = EbtFindRule(rule);
    unsigned i;
    if (!r)
        return EBT_EXCLUDED;
    for (i = 0; i < EBT_ROSTER; i++)
    {
        const struct EbtSlot *m = &group->slots[i];
        const struct EbtSet *s = EbtGetSet(m->setId);
        if (!m->setId && !m->itemId)
        {
            if (requireFull)
                return EBT_INCOMPLETE;
            continue;
        }
        if (!s || s->ruleId != rule || s->level < r->minLevel || s->level > r->maxLevel)
            return EBT_EXCLUDED;
        if (EbtMember(group, s->id) != i)
            return EBT_DUPLICATE;
        if (!EbtAllowed(m->itemId, s->speciesId))
            return EBT_WRONG_ITEM;
        if (r->uniqueItems && m->itemId && EbtItemOwner(group, m->itemId) != i)
            return EBT_SAME_ITEM;
    }
    if (requireFull && !EbtTrioMask(group, rule, 0))
        return EBT_NO_TRIO;
    return EBT_LEGAL;
}

uint8_t EbtEquip(struct EbtRoster *group, uint8_t rule, uint8_t pos, uint16_t item)
{
    struct EbtRoster copy;
    const struct EbtRule *r = EbtFindRule(rule);
    uint8_t owner, fail;
    if (!r || pos >= EBT_ROSTER || !group->slots[pos].setId)
        return EBT_BAD_SLOT;
    copy = *group;
    owner = EbtItemOwner(group, item);
    if (r->uniqueItems && owner != EBT_ROSTER)
        copy.slots[owner].itemId = copy.slots[pos].itemId;
    copy.slots[pos].itemId = item;
    fail = EbtCheckGroup(&copy, rule, 0);
    if (!fail)
        *group = copy;
    return fail;
}

uint8_t EbtChoose(const struct EbtRoster *group, uint8_t rule, struct EbtOrder *order, uint8_t count, uint8_t pos)
{
    unsigned i;
    uint8_t mask;
    if (pos >= EBT_ROSTER || count >= EBT_ACTIVE)
        return EBT_BAD_SLOT;
    mask = 1u << pos;
    for (i = 0; i < count; i++)
    {
        uint8_t bit;
        if (order->indices[i] >= EBT_ROSTER)
            return EBT_BAD_SLOT;
        bit = 1u << order->indices[i];
        if (mask & bit)
            return EBT_DUPLICATE;
        mask |= bit;
    }
    if (!EbtTrioMask(group, rule, mask))
        return EBT_NO_TRIO;
    order->indices[count] = pos;
    return EBT_LEGAL;
}

uint8_t EbtOrderValid(const struct EbtRoster *group, uint8_t rule, const struct EbtOrder *order)
{
    struct EbtOrder copy = *order;
    return EbtCheckGroup(group, rule, 1) == EBT_LEGAL
        && EbtChoose(group, rule, &copy, 2, order->indices[2]) == EBT_LEGAL;
}
