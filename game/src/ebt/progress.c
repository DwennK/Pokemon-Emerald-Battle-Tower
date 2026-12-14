#include "ebt/progress.h"

static uint8_t Matches(const struct EbtRun *run, const struct EbtBattleResult *result)
{
    return result->encounterId == run->encounterId && result->encounterId
        && result->outcome >= EBT_WIN && result->outcome <= EBT_FORFEIT
        && result->playerFaints <= EBT_ACTIVE;
}

uint8_t EbtAccount(struct EbtRun *run, const struct EbtBattleResult *result, uint8_t length)
{
    if (!Matches(run, result) || run->phase != EBT_BATTLE || run->round >= length)
        return 0;
    run->phase = EBT_RESULT;
    if (result->outcome == EBT_WIN)
    {
        run->round++;
        if (run->mode == EBT_CUP && !result->playerFaints)
            run->retries++;
    }
    return 1;
}

uint8_t EbtAdvance(struct EbtRun *run, const struct EbtBattleResult *result, uint8_t length)
{
    if (!Matches(run, result) || run->phase != EBT_RESULT || run->round > length)
        return EBT_STEP_ERROR;
    if (run->mode == EBT_FREE)
    {
        run->phase = EBT_FINISHED;
        return EBT_STEP_END;
    }
    if (result->outcome == EBT_WIN)
    {
        if (run->round == length)
        {
            run->phase = EBT_FINISHED;
            return EBT_STEP_AWARD;
        }
        run->phase = EBT_PREVIEW;
        return EBT_STEP_NEXT;
    }
    if (result->outcome == EBT_DRAW || run->retries)
    {
        run->phase = EBT_RETRY;
        return EBT_STEP_RETRY;
    }
    run->phase = EBT_FINISHED;
    return EBT_STEP_END;
}

uint8_t EbtRematch(struct EbtRun *run, const struct EbtBattleResult *result)
{
    if (run->phase != EBT_RETRY || !Matches(run,result) || result->outcome == EBT_WIN)
        return 0;
    if (result->outcome != EBT_DRAW)
    {
        if (!run->retries)
            return 0;
        run->retries--;
    }
    run->phase = EBT_PREVIEW;
    return 1;
}
