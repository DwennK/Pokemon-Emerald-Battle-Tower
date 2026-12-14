#include "global.h"
#include "ebt_archive.h"

// A stable stage key also indexes the two independent record books.
// First opponent IDs refer to the authored teams, never to a random pool.
const struct EbtStage gEbtStages[EBT_EVENTS] =
{
    {{  1,  81}, EBT_CUP, EBT_LOW,     0, 8},
    {{  9,  89}, EBT_CUP, EBT_SMALL,   0, 8},
    {{ 17,  97}, EBT_CUP, EBT_MIDDLE,  0, 8},
    {{ 25, 105}, EBT_CUP, EBT_MIDDLE,  1, 8},
    {{ 33, 113}, EBT_CUP, EBT_MIDDLE,  2, 8},
    {{ 41, 121}, EBT_CUP, EBT_MIDDLE,  3, 8},
    {{ 49, 129}, EBT_CUP, EBT_SUPREME, 0, 8},
    {{ 57, 137}, EBT_CUP, EBT_SUPREME, 1, 8},
    {{ 65, 145}, EBT_CUP, EBT_SUPREME, 2, 8},
    {{ 73, 153}, EBT_CUP, EBT_SUPREME, 3, 8},
    {{161, 199}, EBT_CHAMPIONS, EBT_MIDDLE,  0, 4},
    {{165, 203}, EBT_CHAMPIONS, EBT_MIDDLE,  1, 4},
    {{169, 207}, EBT_CHAMPIONS, EBT_MIDDLE,  2, 4},
    {{173, 211}, EBT_CHAMPIONS, EBT_MIDDLE,  3, 4},
    {{177, 215}, EBT_CHAMPIONS, EBT_SUPREME, 4, 4},
    {{181, 219}, EBT_CHAMPIONS, EBT_SUPREME, 5, 4},
    {{185, 223}, EBT_CHAMPIONS, EBT_SUPREME, 6, 4},
    {{189, 227}, EBT_CHAMPIONS, EBT_SUPREME, 7, 4},
    {{193, 231}, EBT_CHAMPIONS, EBT_SUPREME, 8, 5},
    {{198, 236}, EBT_CHAMPIONS, EBT_SUPREME, 9, 1}
};

u8 EbtStageId(u8 mode, u8 rule, u8 division)
{
    u8 i;
    for (i = 0; i < EBT_EVENTS; i++)
    {
        const struct EbtStage *s = &gEbtStages[i];
        if (s->mode == mode && s->rule == rule && s->division == division)
            return i;
    }
    return EBT_NO_EVENT;
}

u16 EbtMatchId(const struct EbtRun *run)
{
    u8 i = EbtStageId(run->mode, run->ruleId, run->division);
    if (i >= EBT_EVENTS || run->route > 1 || run->round >= gEbtStages[i].rounds)
        return 0;
    return gEbtStages[i].first[run->route] + run->round;
}

bool8 EbtUnlocked(u8 route, u8 event)
{
    u8 i;
    if (event >= EBT_EVENTS || route > 1 || (route && !EbtCleared(0, EBT_FINAL)))
        return FALSE;
    if (event < EBT_CUP_COUNT)
        return !gEbtStages[event].division || EbtCleared(route, event-1);
    if (event == EBT_LEAGUE || event == EBT_FINAL)
        for (i = event == EBT_LEAGUE ? EBT_CUP_COUNT : 0; i < event; i++)
            if (!EbtCleared(route, i))
                return FALSE;
    return TRUE;
}
