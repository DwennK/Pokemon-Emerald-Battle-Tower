#include <assert.h>
#include <stdio.h>
#include "ebt/progress.h"
#include "ebt/strategy.h"

static void outcome(unsigned mode, unsigned step, unsigned credits, unsigned result, unsigned kos)
{
    struct EbtRun run = { .mode = mode, .phase = EBT_BATTLE, .round = step, .retries = credits,
                          .encounterId = 8, .opponentId = 33 };
    struct EbtBattleResult value = { .encounterId = 7, .outcome = result, .playerFaints = kos };
    assert(!EbtAccount(&run,&value,8));
    value.encounterId++;
    assert(EbtAccount(&run,&value,8));
    assert(!EbtAccount(&run,&value,8));
    unsigned won = result == EBT_WIN;
    unsigned expected = credits + (mode == EBT_CUP && won && !kos);
    assert(run.retries == expected && run.round == step + won);
    assert(!EbtRematch(&run,&value));
    unsigned advance = EbtAdvance(&run,&value,8);
    assert(EbtAdvance(&run,&value,8) == EBT_STEP_ERROR);
    assert(run.retries == expected && run.round == step + won);
    if (mode == EBT_FREE)
        assert(advance == EBT_STEP_END);
    else if (won)
        assert(advance == (step == 7 ? EBT_STEP_AWARD : EBT_STEP_NEXT));
    else if (credits || result == EBT_DRAW) {
        assert(advance == EBT_STEP_RETRY);
        assert(EbtRematch(&run,&value));
        assert(run.retries == credits - (result!=EBT_DRAW));
        assert(run.opponentId == 33 && run.phase == EBT_PREVIEW && run.round == step);
    } else {
        assert(advance == EBT_STEP_END);
    }
    assert(!EbtRematch(&run,&value));
}

int main(void)
{
    for (unsigned mode = 0; mode <= EBT_FREE; mode++)
        for (unsigned step = 0; step < 8; step++)
            for (unsigned credits = 0; credits <= step; credits++)
                for (unsigned result = EBT_WIN; result <= EBT_FORFEIT; result++)
                    for (unsigned kos = 0; kos <= 3; kos++)
                        outcome(mode,step,credits,result,kos);
    const uint8_t rockground[] = {5,4}, ghost[] = {7,7}, dark[] = {17,17};
    assert(EbtEffect(11,rockground)==16 && !EbtEffect(0,ghost) && !EbtEffect(14,dark));
    struct EbtChoices own = {.cap=50};
    struct EbtPublicTeam seen = {0};
    struct EbtOrder a,b;
    for (unsigned i = 0; i < 6; i++) {
        own.own.members[i].level = 15+i;
        own.options[i].speed = i*30;
        own.options[i].power[0] = 100;
        own.options[i].types[0] = 10+i;
        seen.members[i].level = 15+i;
        seen.members[i].types[0] = 4;
        seen.members[i].types[1] = 5;
    }
    for (unsigned skill = 0; skill <= 5; skill++) {
        own.skill = skill;
        assert(EbtDecideOrder(&own,&seen,&a));
        assert(EbtDecideOrder(&own,&seen,&b));
        unsigned mask = 0, sum = 0;
        for (unsigned i = 0; i < 3; i++) {
            assert(a.indices[i] == b.indices[i] && a.indices[i]<6 && !(mask & (1u<<a.indices[i])));
            mask |= 1u<<a.indices[i];
            sum += own.own.members[a.indices[i]].level;
        }
        assert(sum <= 50);
    }
    puts("PASS: 1728 series transitions, idempotency, credits, chart and six CPU tiers");
    return 0;
}
