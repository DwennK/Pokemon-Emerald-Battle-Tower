#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "ebt/selection.h"

// Separate reference implementation: enumerate positions, no precomputed triples.
static unsigned reference(const uint8_t *level, unsigned limit, unsigned required)
{
    unsigned result = 0;
    for (unsigned a = 0; a < 4; a++)
        for (unsigned b = a + 1; b < 5; b++)
            for (unsigned c = b + 1; c < 6; c++) {
                unsigned bits = (1u << a) | (1u << b) | (1u << c);
                if ((bits & required) != required || (limit && (unsigned)(level[a]+level[b]+level[c]) > limit))
                    continue;
                unsigned i = 0;
                while (i < 20 && ebtTriples[i] != bits)
                    i++;
                assert(i < 20);
                result |= 1u << i;
            }
    return result;
}

static void triples(void)
{
    uint8_t levels[6];
    for (unsigned n = 0; n < 46656; n++) {
        unsigned base6 = n;
        for (unsigned i = 0; i < 6; i++, base6 /= 6)
            levels[i] = 15 + base6 % 6;
        for (unsigned required = 0; required < 64; required++)
            assert(EbtTriplesForLevels(levels, 50, required) == reference(levels, 50, required));
    }
    const uint8_t all[] = {100,100,100,100,100,100};
    const uint8_t edge[] = {20,16,15,15,17,18};
    assert(EbtTriplesForLevels(all, 0, 0) == 0xfffff);
    assert(EbtTriplesForLevels(edge, 50, 1));
    assert(!EbtTriplesForLevels(edge, 50, 3));
    assert(EbtTriplesForLevels(edge, 50, 13));
}

// Build a six containing each rental, then use that very rental as its lead.
// The two cheapest available teammates minimize the sum of levels.
static void witness(const struct EbtSet *s, const struct EbtRule *r)
{
    struct EbtRoster six = {0};
    const struct EbtOrder order = {{0,1,2}};
    six.slots[0].setId = s->id;
    unsigned n = 1;
    for (unsigned level = r->minLevel; level <= r->maxLevel && n < 6; ++level)
        for (unsigned i = (s->ruleId-1)*EBT_DEX+1; i <= s->ruleId*EBT_DEX && n < 6; ++i) {
            const struct EbtSet *mate = EbtGetSet(i);
            if (mate && i != s->id && mate->level == level)
                six.slots[n++].setId = i;
        }
    assert(n == 6);
    assert(EbtCheckGroup(&six,s->ruleId,1) == EBT_LEGAL);
    assert(EbtTrioMask(&six,s->ruleId,1) & 1u);
    assert(EbtOrderValid(&six,s->ruleId,&order));
}

int main(void)
{
    struct EbtRoster party = {{{1,0},{4,0},{7,0},{25,0},{19,0},{104,0}}};
    struct EbtOrder order = {{0}};
    struct EbtRoster copy;
    unsigned sets = 0;
    triples();
    assert(!EbtGetSet(0) && !EbtGetSet(65535) && !EbtGetGear(65535));
    for (unsigned i = 1; i <= EBT_SET_MAX; i++) {
        const struct EbtSet *s = EbtGetSet(i);
        if (!s)
            continue;
        sets++;
        const struct EbtRule *r = EbtFindRule(s->ruleId);
        assert(r && r->minLevel <= s->level && s->level <= r->maxLevel);
        assert((i - 1)/386 + 1 == s->ruleId && s->nature == s->personality % 25);
        assert(s->moves[0] && s->abilitySlot < 2);
        unsigned ev = 0;
        for (unsigned j = 0; j < 6; j++) {
            assert(s->iv[j] <= 31);
            ev += s->ev[j];
        }
        assert(ev <= 510);
        witness(s,r);
    }
    assert(EbtCheckGroup(&party, 1, 1) == EBT_LEGAL);
    assert(EbtCheckGroup(&party, 2, 1) == EBT_EXCLUDED);
    assert(!EbtChoose(&party, 1, &order, 0, 1));
    assert(EbtChoose(&party, 1, &order, 1, 1) == EBT_DUPLICATE);
    assert(!EbtChoose(&party, 1, &order, 1, 0));
    assert(!EbtChoose(&party, 1, &order, 2, 2));
    assert(EbtOrderValid(&party, 1, &order));
    assert(!EbtEquip(&party, 1, 3, 202)); // Light Ball
    assert(!EbtEquip(&party, 1, 0, 200)); // Leftovers
    copy = party;
    assert(EbtEquip(&party, 1, 3, 200) == EBT_WRONG_ITEM);
    assert(EbtEquip(&party, 1, 0, 202) == EBT_WRONG_ITEM);
    assert(!memcmp(&party, &copy, sizeof(copy)));
    assert(!EbtEquip(&party, 1, 3, 0));
    assert(!EbtEquip(&party, 1, 3, 200));
    assert(!party.slots[0].itemId && party.slots[3].itemId == 200);
    party.slots[0].itemId = 200;
    assert(EbtCheckGroup(&party, 1, 1) == EBT_SAME_ITEM);
    party.slots[0].itemId = 0;
    party.slots[4] = party.slots[1];
    assert(EbtCheckGroup(&party, 1, 1) == EBT_DUPLICATE);
    party.slots[4].setId = 0;
    assert(EbtCheckGroup(&party, 1, 1) == EBT_INCOMPLETE);
    printf("PASS: %u configurations playable as lead, 2985984 trio masks, order, clauses and atomic swaps\n", sets);
    return 0;
}
