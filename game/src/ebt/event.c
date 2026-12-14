#include "global.h"
#include "ebt_settings.h"
#include "ebt_event.h"
#include "ebt_ui.h"
#include "ebt_archive.h"
#include "ebt/progress.h"
#include "constants/trainers.h"
#include "pokemon.h"

static void DrawBrief(void)
{
    const struct EbtRival *r = EbtCurrentRival();
    UiBegin(EbtStageName(), NULL, RUN.mode == EBT_FREE ? L(TRAIN_NEXT) : L(PREVIEW_HINT));
    UiPrint(147, 1, I_MINT, L(MATCH));
    UiRatio(234, 1, I_WHITE, RUN.round + 1, SERIES.length);
    UiPoster(POSTER_BRIEF + RUN.ruleId - 1);
    UiTrainer(r->look, 43, 62);
    UiPrint(93, 25, I_GRAY, L(OPPONENT));
    UiBold(93, 40, I_SAND, r->name);
    UiPrint(93, 59, I_MINT, EbtText(ET_STYLE_RUSH + r->style));
    if (RUN.mode == EBT_CUP)
    {
        UiPrint(93, 80, I_GRAY, L(CREDITS));
        UiNumber(224, 80, I_WHITE, RUN.retries);
    }
    else
        UiPrint(93, 80, I_ICE, EbtText(ET_VENUE_FIRST + SERIES.arena));
    if (PREF(HINT))
    {
        static const u8 settings[][23] = {_("SELECT  Paramètres"),_("SELECT  Settings")};
        UiRight(228,93,I_SAND,settings[EBT_LANGUAGE]);
    }
    UiCard(5, 107, 230, 32, I_ROW);
    UiFit(11, 115, 219, I_WHITE, r->intro[EBT_LANGUAGE]);
}

static u8 PickNumber(u8 slot)
{
    u8 i;
    for (i = 0; i < SERIES.count; i++)
        if (SERIES.player.indices[i] == slot)
            return i + 1;
    return 0;
}

static void DrawPreview(void)
{
    u8 side, i;
    u16 sum = 0;
    u8 cap = EbtFindRule(RUN.ruleId)->levelSumLimit;
    const struct EbtVisibleMember *m;
    UiBegin(gSaveBlock2Ptr->playerName, EbtRivalName(), SERIES.side ? L(RIVAL_HINT) : L(TRIO_HINT));
    UiCenter(121, 1, I_SAND, L(VS));
    UiBox(119, 18, 2, 92, I_TEAL);
    for (side = 0; side < 2; side++)
    {
        const struct EbtPublicTeam *team = side ? &SERIES.rivalView : &SERIES.playerView;
        for (i = 0; i < EBT_ROSTER; i++)
        {
            u8 x = side ? 122 : 2;
            u8 y = 18 + i * 15;
            u8 rank = side ? 0 : PickNumber(i);
            bool8 focus = SERIES.side == side && SERIES.row == i;
            m = &team->members[i];
            UiCard(x, y, 116, 14, focus ? I_GOLD : rank ? I_TEAL : i & 1 ? I_DARK : I_ROW);
            if (rank)
            {
                sum += m->level;
                UiBox(x + 2, y + 1, 13, 12, I_MINT);
                UiNumber(x + 11, y, I_INK, rank);
            }
            UiFit(x + (side ? 6 : 18), y, 73, focus ? I_INK : I_WHITE, EbtName(m->speciesId));
            UiNumber(x + 111, y, focus ? I_INK : I_ICE, m->level);
        }
    }
    m = SERIES.side ? &SERIES.rivalView.members[SERIES.row] : &SERIES.playerView.members[SERIES.row];
    UiCard(2, 110, 236, 32, I_BAY);
    UiTypes(m->speciesId, 8, 111, 92, I_MINT);
    UiRight(230, 111, I_WHITE, EbtItemName(m->itemId));
    UiPrint(8, 126, I_GRAY, L(LIMIT));
    if (cap)
        UiRatio(129, 126, I_SAND, sum, cap);
    else
        UiNumber(129, 126, I_SAND, sum);
    UiRatio(230, 126, I_WHITE, SERIES.count, 3);
}

static void DrawVersus(void)
{
    u8 i;
    UiBegin(EbtStageName(), NULL, L(START_MATCH));
    UiPrint(147, 1, I_MINT, L(MATCH));
    UiRatio(234, 1, I_WHITE, RUN.round + 1, SERIES.length);
    UiPoster(POSTER_VS);
    UiTrainer(gSaveBlock2Ptr->playerGender ? FACILITY_CLASS_MAY : FACILITY_CLASS_BRENDAN, 55, 52);
    UiTrainer(EbtRivalClass(), 184, 52);
    UiCenter(54, 84, I_MINT, gSaveBlock2Ptr->playerName);
    UiCenter(185, 84, I_SAND, EbtRivalName());
    for (i = 0; i < EBT_ACTIVE; i++)
    {
        const struct EbtSet *m = EbtGetSet(RUN.locked.slots[SERIES.player.indices[i]].setId);
        UiCard(4 + i * 79, 106, 74, 33, i ? I_ROW : I_CYAN);
        UiNumber(25 + i * 79, 115, I_SAND, i+1);
        UiIcon(m, 48 + i * 79, 120, i == 0);
    }
}

static void DrawResult(void)
{
    const struct EbtRival *r = EbtCurrentRival();
    bool8 win = SERIES.result.outcome == EBT_WIN;
    UiBegin(EbtStageName(), EbtRivalName(), L(NEXT_HINT));
    UiCard(5, 22, 230, 115, I_ROW);
    UiBold(14, 26, win ? I_MINT : I_SAND, EbtText(ET_VICTORY + SERIES.result.outcome - 1));
    UiRatio(222, 27, I_ICE, RUN.round, SERIES.length);
    UiPrint(14, 48, I_GRAY, L(KOS));
    UiNumber(112, 48, I_WHITE, SERIES.result.playerFaints);
    UiPrint(130, 48, I_GRAY, L(TURNS));
    UiNumber(221, 48, I_WHITE, SERIES.result.turns);
    if (RUN.mode == EBT_CUP)
    {
        UiPrint(14, 67, I_GRAY, L(CREDITS));
        UiNumber(112, 67, I_WHITE, RUN.retries);
    }
    else
        UiPrint(14, 67, I_MINT, RUN.mode == EBT_FREE ? L(TRAIN_RULE) : L(FESTIVAL));
    if (SERIES.perfect)
        UiPrint(130, 67, I_SAND, L(BONUS));
    {
        u8 i;
        for (i = 0; i < SERIES.length; i++)
        {
            u8 w = 216 / SERIES.length;
            UiBox(12 + w*i, 86, w-2, 3, i < RUN.round ? I_MINT : I_BLUE);
        }
    }
    UiPrint(14, 93, I_MINT, r->name);
    UiFit(14, 111, 212, I_WHITE, SERIES.result.outcome == EBT_DRAW ? L(FREE_RETRY)
        : win ? r->loss[EBT_LANGUAGE] : r->win[EBT_LANGUAGE]);
}

static void DrawRetry(void)
{
    UiBegin(EbtStageName(), EbtRivalName(), L(RETRY_HINT));
    UiPoster(POSTER_RETRY);
    UiCenter(150, 29, I_SAND, SERIES.result.outcome == EBT_DRAW ? L(FREE_RETRY) : L(TAKE_RETRY));
    UiFit(73, 50, 155, I_ICE, L(RETRY_NOTE));
    UiPrint(75, 73, I_MINT, L(CREDITS));
    UiNumber(215, 73, I_WHITE, RUN.retries);
    UiRibbon(EBT_ROSTER);
}

static void DrawEnd(void)
{
    UiBegin(L(FINISHED), EbtStageName(), L(MENU_HINT));
    UiCard(6, 20, 228, 71, I_ROW);
    UiPrint(14, 31, I_MINT, L(SERIES_PROGRESS));
    UiRatio(222, 31, I_WHITE, RUN.round, SERIES.length);
    UiCenter(120, 60, I_SAND, GATE.mode == EBT_CUP ? L(DEFEAT_NOTE)
             : GATE.division == 9 ? L(FANG_LOST) : L(TOWER_LOST));
    UiOption(10, 100, 220, UI.cursor == 0, L(PLAY_AGAIN));
    UiOption(10, 119, 220, UI.cursor == 1, GATE.mode == EBT_CUP ? L(EXIT_EVENT)
             : GATE.division == 9 ? L(FANG_EXIT) : L(TOWER_EXIT));
}

void UiEventDraw(void)
{
    switch (UI.scene)
    {
    case ST_CUP:
    case ST_RULES:
    case ST_FREE:
    case ST_RECORDS:
    case ST_STATS:
    case ST_TOWER:
    case ST_FANG:
    case ST_ROUTE:
    case ST_ENDING: UiGateDraw(); break;
    case ST_BRIEF: DrawBrief(); break;
    case ST_PREVIEW: DrawPreview(); break;
    case ST_VS: DrawVersus(); break;
    case ST_RESULT: DrawResult(); break;
    case ST_RETRY: DrawRetry(); break;
    case ST_FINISH: DrawEnd(); break;
    case ST_AWARD: UiAward(); break;
    default:
        UiBegin(L(CUPS), NULL, L(NEXT_HINT));
        UiCenter(120, 72, I_RED, L(MATCH_ERROR));
        break;
    }
}

void UiEventHome(void)
{
    UI.start = 1;
    UI.target = EBT_ROSTER;
    UiScene(EbtGateHome());
}

void EbtOpenCups(void)
{
    memset(&GATE, 0, sizeof(GATE));
    if (EbtSuspended())
    {
        if (!EbtRestore())
        {
            EbtUnpause();
            UiOpen(ST_MATCH_ERROR);
            return;
        }
        GATE.mode = RUN.mode;
        GATE.division = RUN.division;
        UI.rule = RUN.ruleId;
        UI.start = 1;
        UI.slot = 0;
        UI.target = EBT_ROSTER;
        GROUP = RUN.locked;
        UiList(EBT_NUMBER(SLOT(0).setId));
        UiOpen(ST_BRIEF);
        return;
    }
    UI.rule = EBT_LOW;
    UiEventHome();
    UiOpen(ST_CUP);
}

void UiRegister(void)
{
    UI.start = 1;
    UI.slot = 0;
    UI.target = EBT_ROSTER;
    UiList(UI.number);
    if (EbtCheckGroup(&GROUP, UI.rule, TRUE) == EBT_LEGAL)
        UiScene(ST_ROSTER);
}

static void Brief(void)
{
    const struct EbtRival *r;
    RUN.opponentId = RUN.mode == EBT_FREE ? GATE.rival : EbtMatchId(&RUN);
    r = EbtCurrentRival();
    if (!r)
    {
        UiScene(ST_MATCH_ERROR);
        return;
    }
    SERIES.skill = RUN.mode == EBT_FREE ? GATE.difficulty : r->skill;
    SERIES.arena = RUN.mode == EBT_FREE ? GATE.arena : r->arena;
    if (!EbtPrepareMatch())
        UiScene(ST_MATCH_ERROR);
    else
        UiScene(ST_BRIEF);
}

void UiBeginRun(void)
{
    const struct EbtRule *rule = EbtFindRule(UI.rule);
    u8 stage = EbtGateKey();
    if (!rule || (GATE.mode != EBT_FREE && !EbtUnlocked(EbtRoute(),stage)) || EbtCheckGroup(&GROUP, UI.rule, TRUE))
    {
        UiScene(ST_MATCH_ERROR);
        return;
    }
    memset(&SERIES, 0, sizeof(SERIES));
    RUN.locked = GROUP;
    RUN.ruleId = UI.rule;
    RUN.retries = rule->initialRetries;
    RUN.mode = GATE.mode;
    RUN.division = GATE.division;
    RUN.dataVersion = EBT_DATA_VERSION;
    RUN.route = EbtRoute();
    SERIES.length = GATE.mode == EBT_FREE ? 1 : gEbtStages[stage].rounds;
    Brief();
    if (UI.scene == ST_BRIEF)
    {
        PlayNewMapMusic(EbtTourMusic(FALSE));
        EbtRecordEntry();
    }
}

static void Toggle(void)
{
    u8 rank = PickNumber(SERIES.row);
    u8 i;
    if (rank)
    {
        for (i = rank; i < SERIES.count; i++)
            SERIES.player.indices[i - 1] = SERIES.player.indices[i];
        SERIES.count--;
    }
    else if (SERIES.count == EBT_ACTIVE)
        UiNote(ET_ENOUGH, ST_PREVIEW);
    else if (EbtChoose(&RUN.locked, RUN.ruleId, &SERIES.player, SERIES.count, SERIES.row))
        UiNote(ET_NO_FIT, ST_PREVIEW);
    else
        SERIES.count++;
    UiRedraw();
}

static void PickInput(void)
{
    if (UiVertical())
    {
        SERIES.row = UiNext(SERIES.row, UiVertical(), EBT_ROSTER);
        UiRedraw();
    }
    else if (UiHorizontal())
    {
        SERIES.side ^= 1;
        UiRedraw();
    }
    else if (KEY(B_BUTTON))
    {
        if (SERIES.side)
            SERIES.side = 0;
        else if (SERIES.count)
            SERIES.count--;
        else
            UiScene(ST_BRIEF);
        UiRedraw();
    }
    else if (KEY(A_BUTTON) && !SERIES.side)
        Toggle();
    else if (KEY(START_BUTTON))
    {
        if (SERIES.count == EBT_ACTIVE)
            UiScene(ST_VS);
        else
            UiNote(ET_NEED_TRIO, ST_PREVIEW);
    }
}

void EbtAfterBattle(void)
{
    const struct EbtBattleResult *r = &SERIES.result;
    if (!EbtAccount(&RUN, r, SERIES.length))
    {
        UiResume(ST_MATCH_ERROR);
        return;
    }
    EbtRecordResult();
    SERIES.perfect = RUN.mode == EBT_CUP && r->outcome == EBT_WIN && !r->playerFaints;
    PlayNewMapMusic(r->outcome == EBT_WIN ? MUS_VICTORY_TRAINER : MUS_B_TOWER_RS);
    UiResume(ST_RESULT);
}

static void EndRun(void)
{
    RUN.phase = EBT_FINISHED;
    RUN.retries = 0;
    UI.cursor = 0;
    UiScene(ST_FINISH);
}

static void Advance(void)
{
    switch (EbtAdvance(&RUN, &SERIES.result, SERIES.length))
    {
    case EBT_STEP_NEXT:
        PlayNewMapMusic(EbtTourMusic(FALSE));
        Brief();
        break;
    case EBT_STEP_RETRY:
        UiScene(ST_RETRY);
        break;
    case EBT_STEP_AWARD:
        GATE.newTitle = !EbtCleared(RUN.route, EbtGateKey());
        EbtRecordTitle();
        RUN.retries = 0;
        PlayNewMapMusic(MUS_HALL_OF_FAME);
        UiScene(ST_AWARD);
        break;
    case EBT_STEP_END:
        if (RUN.mode == EBT_FREE)
        {
            RUN.phase = EBT_IDLE;
            PlayNewMapMusic(MUS_B_ARENA);
            UiEventHome();
        }
        else
            EndRun();
        break;
    default:
        UiScene(ST_MATCH_ERROR);
        break;
    }
}

void UiEventInput(void)
{
    switch (UI.scene)
    {
    case ST_CUP:
    case ST_FREE:
    case ST_RULES:
    case ST_RECORDS:
    case ST_STATS:
    case ST_TOWER:
    case ST_FANG:
    case ST_ROUTE:
    case ST_ENDING:
        UiGateInput();
        break;
    case ST_BRIEF:
        if (KEY(START_BUTTON) && RUN.mode != EBT_FREE)
            UiSave(ST_BRIEF);
        else if (KEY(B_BUTTON))
        {
            if (RUN.mode == EBT_FREE)
            {
                RUN.phase = EBT_IDLE;
                UiEventHome();
            }
            else
                UiAsk(ET_GIVE_UP, ST_BRIEF);
        }
        else if (KEY(A_BUTTON))
            UiScene(ST_PREVIEW);
        break;
    case ST_PREVIEW:
        PickInput();
        break;
    case ST_VS:
        if (KEY(B_BUTTON))
            UiScene(ST_PREVIEW);
        else if (KEY(A_BUTTON | START_BUTTON))
            UiBattle();
        break;
    case ST_CONFIRM:
        if (KEY(A_BUTTON))
            EndRun();
        break;
    case ST_RESULT:
        if (KEY(A_BUTTON | B_BUTTON))
            Advance();
        break;
    case ST_RETRY:
        if (KEY(B_BUTTON))
            UiAsk(ET_RETRY_DECLINE, ST_RETRY);
        else if (KEY(A_BUTTON))
        {
            if (EbtRematch(&RUN, &SERIES.result) && EbtPrepareMatch())
            {
                EbtRecordRetry();
                UiScene(ST_PREVIEW);
            }
            else
                UiScene(ST_MATCH_ERROR);
        }
        break;
    case ST_FINISH:
        if (UiVertical())
        {
            UI.cursor ^= 1;
            UiRedraw();
        }
        else if (KEY(B_BUTTON) || (KEY(A_BUTTON) && UI.cursor))
        {
            RUN.phase = EBT_IDLE;
            UiEventHome();
        }
        else if (KEY(A_BUTTON))
        {
            RUN.phase = EBT_IDLE;
            UiRegister();
        }
        break;
    case ST_AWARD:
        if (KEY(START_BUTTON))
        {
            UiSave(ST_AWARD);
            break;
        }
        if (EbtGateKey() == EBT_FINAL && KEY(A_BUTTON | B_BUTTON))
        {
            RUN.phase = EBT_IDLE;
            UiEndStory();
            break;
        }
        // fallthrough
    case ST_MATCH_ERROR:
        if (KEY(A_BUTTON | B_BUTTON))
        {
            RUN.phase = EBT_IDLE;
            UiEventHome();
        }
        break;
    }
}
