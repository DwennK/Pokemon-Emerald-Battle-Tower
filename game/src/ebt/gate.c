#include "global.h"
#include "ebt_ui.h"
#include "ebt_archive.h"
#include "constants/trainers.h"

EWRAM_DATA struct EbtGate gEbtGate = {0};

u8 EbtGateKey(void)
{
    return EbtStageId(GATE.mode, UI.rule, GATE.division);
}

u8 EbtGateHome(void)
{
    if (GATE.mode == EBT_CHAMPIONS)
        return GATE.division == 9 ? ST_FANG : ST_TOWER;
    return GATE.mode == EBT_FREE ? ST_FREE : ST_CUP;
}

const u8 *EbtStageName(void)
{
    u8 key = EbtGateKey();
    return key < EBT_EVENTS ? EbtText(ET_STAGE_0 + key) : L(PRACTICE);
}

static void BeginGate(u8 mode)
{
    memset(&GATE, 0, sizeof(GATE));
    GATE.mode = mode;
    GATE.route = EbtRoute();
    UI.rule = EBT_LOW;
    UI.target = EBT_ROSTER;
    UI.start = 1;
}

static void SelectRival(s8 direction)
{
    s16 id = GATE.rival;
    u16 i;
    for (i = 0; i < EbtRivalCount(); i++)
    {
        const struct EbtRival *r;
        id += direction;
        if (id > EbtRivalCount())
            id = 1;
        if (id < 1)
            id = EbtRivalCount();
        r = EbtRival(id);
        if (r && r->rule == UI.rule && (EbtCleared(0, EBT_FINAL) || !((id >= 81 && id <= 160) || id >= 199)))
        {
            GATE.rival = id;
            return;
        }
    }
    GATE.rival = 0;
}

void EbtOpenFree(void)
{
    BeginGate(EBT_FREE);
    GATE.difficulty = 2;
    SelectRival(1);
    UiOpen(ST_FREE);
}

void EbtOpenRecords(void)
{
    BeginGate(EBT_CUP);
    UI.start = 0;
    UiOpen(ST_RECORDS);
}

static void DrawCup(void)
{
    const struct EbtRule *r = EbtFindRule(UI.rule);
    u8 key = EbtGateKey();
    bool8 open = EbtUnlocked(EbtRoute(),key);
    bool8 won = EbtCleared(EbtRoute(),key);
    struct EbtRecord record = EbtGetRecord(EbtRoute(),key);
    const struct EbtRival *rival = EbtRival(gEbtStages[key].first[EbtRoute()]);
    UiBegin(L(CUPS), EbtRuleName(UI.rule), L(CUP_HINT));
    UiPoster(POSTER_CUP + UI.rule - 1);
    UiBold(34, 21, I_WHITE, EbtText(ET_CORAL + UI.rule - 1));
    UiPrint(14, 39, I_GRAY, L(DIVISION));
    UiRatio(143, 39, I_ICE, GATE.division+1, r->divisions);
    UiPrint(14, 54, I_GRAY, L(LEVELS));
    if (r->minLevel < r->maxLevel)
    {
        UiNumber(112, 54, I_WHITE, r->minLevel);
        UiPrint(115, 54, I_GRAY, L(DASH));
    }
    UiNumber(143, 54, I_WHITE, r->maxLevel);
    UiPrint(14, 69, I_GRAY, L(LIMIT));
    if (r->levelSumLimit)
        UiNumber(143, 69, I_SAND, r->levelSumLimit);
    else
        UiRight(143, 69, I_SAND, L(INFINITE));
    UiPrint(14, 84, I_GRAY, L(BEST_WIN));
    UiRatio(143, 84, I_WHITE, record.bestRound, r->rounds);
    if (won)
        UiTrophy(167, 34, UI.rule + 4*EbtRoute());
    else if (!open)
    {
        UiCard(160, 48, 63, 20, I_INK);
        UiCenter(192, 51, I_ICE, L(LOCKED));
    }
    else if (rival)
        UiTrainer(rival->look,192,60);
    if (open)
        UiOption(10,106,220,TRUE,EbtCheckGroup(&GROUP, UI.rule, TRUE) ? L(RENT_FIRST) : L(REGISTER));
    else
        UiCenter(120,106,I_SAND,L(PREV_DIV));
    UiCenter(120,125,I_ICE,L(CUP_OPTIONS));
}

static void DrawRules(void)
{
    UiBegin(L(RULES), EbtRuleName(UI.rule), L(REG_HINT));
    UiCard(5, 22, 230, 39, I_BAY);
    UiCenter(120, 25, I_SAND, EbtText(ET_CL_LOW + UI.rule-1));
    UiCenter(120, 42, I_ICE, EbtText(ET_CL_LOW2 + UI.rule-1));
    UiCenter(120, 69, I_WHITE, L(CL_TEAM));
    UiCenter(120, 86, I_WHITE, L(CL_PLAY));
    UiCenter(120,103, I_MINT,L(CL_BONUS));
    UiCenter(120,120, I_SAND,L(CL_PAUSE));
}

static void DrawFree(void)
{
    const struct EbtRival *r = EbtRival(GATE.rival);
    const u8 *labels[4], *values[4];
    u8 i;
    labels[0] = L(RULES);
    labels[1] = L(OPPONENT);
    labels[2] = L(LEVEL_AI);
    labels[3] = L(TERRAIN);
    values[0] = EbtRuleName(UI.rule);
    values[1] = r ? r->name : L(DASH);
    values[2] = EbtText(ET_AI_FIRST+GATE.difficulty);
    values[3] = EbtText(ET_VENUE_FIRST+GATE.arena);
    UiBegin(L(PRACTICE), L(TRAIN_RULE), L(TRAIN_HINT));
    UiCard(167, 22, 68, 80, I_BAY);
    UiBox(170,25,62,74,I_ICE);
    UiBox(170,83,62,16,I_MINT);
    if (r)
        UiTrainer(r->look, 201, 60);
    for (i = 0; i < 4; i++)
    {
        bool8 on = i == GATE.cursor;
        u8 y = 22 + i*21;
        UiCard(4,y,159,18,on ? I_GOLD : I_ROW);
        UiFit(9,y+1,53,on ? I_INK : I_GRAY,labels[i]);
        UiRight(158,y+1,on ? I_INK : I_WHITE,values[i]);
    }
    UiOption(5,106,230,GATE.cursor == 4,L(TRAIN_OK));
    if (r)
        UiCenter(120,125,I_MINT,EbtText(ET_STYLE_RUSH+r->style));
}

static void DrawRecords(void)
{
    u8 key = GATE.record;
    const struct EbtStage *stage = &gEbtStages[key];
    struct EbtRecord record = EbtGetRecord(GATE.route,key);
    UiBegin(L(BOOK), EbtText(ET_ROUTE_DAY+GATE.route), L(BOOK_HINT));
    UiCard(5,20,230,25,I_BAY);
    UiBold(14,23,I_WHITE,EbtText(ET_STAGE_0 + key));
    UiRatio(223,25,I_MINT,key+1,EBT_EVENTS);
    UiCard(5,49,82,89,I_ROW);
    if (record.titles && key == EBT_FINAL)
        UiFang(21, 64, GATE.route);
    else if (record.titles)
        UiTrophy(21,62,stage->rule + 4*GATE.route);
    else
    {
        UiBox(25,75,42,2,I_CYAN);
        UiCenter(46,87,I_GRAY,EbtUnlocked(GATE.route,key) ? L(EMPTY_TROPHY) : L(LOCKED));
        UiBox(25,111,42,2,I_CYAN);
    }
    UiPrint(96,49,I_GRAY,L(TRIES));
    UiNumber(231,49,I_WHITE,record.attempts);
    UiPrint(96,67,I_GRAY,L(TITLES));
    UiNumber(231,67,I_SAND,record.titles);
    UiPrint(96,85,I_GRAY,L(BEST_WIN));
    UiRatio(231,85,I_WHITE,record.bestRound,stage->rounds);
    UiPrint(96,103,I_GRAY,L(BEST_PERFECT));
    UiNumber(231,103,I_WHITE,record.bestPerfect);
    UiPrint(96,121,I_GRAY,L(BEST_TURNS));
    if (record.fastest)
        UiNumber(231,121,I_MINT,record.fastest);
    else
        UiRight(231,121,I_GRAY,L(DASH));
}

static void DrawStats(void)
{
    u8 i;
    UiBegin(L(STATS),EbtText(ET_ROUTE_DAY+GATE.route),L(STATS_NAV));
    UiCard(4,20,232,25,I_BAY);
    UiBold(14,23,I_SAND,L(TROPHY));
    UiRatio(224,24,I_WHITE,EbtTrophyCount(GATE.route),EBT_EVENTS);
    for (i = 0; i < 8; i++)
    {
        u8 x = 4+(i%2)*118;
        u8 y = 49+(i/2)*23;
        UiCard(x,y,114,20,I_ROW);
        UiPrint(x+4,y+2,I_ICE,EbtText(ET_STAT_WON+i));
        UiNumber(x+109,y+2,I_WHITE,min(EbtStat(GATE.route,i),9999999));
    }
}

void UiGateDraw(void)
{
    switch (UI.scene)
    {
    case ST_CUP: DrawCup(); break;
    case ST_RULES: DrawRules(); break;
    case ST_FREE: DrawFree(); break;
    case ST_RECORDS: DrawRecords(); break;
    case ST_STATS: DrawStats(); break;
    case ST_TOWER:
    case ST_FANG:
    case ST_ROUTE: UiTourDraw(); break;
    case ST_ENDING: UiEndingDraw(); break;
    }
}

static void CupInput(void)
{
    s8 h = UiShoulders() ? UiShoulders() : UiHorizontal();
    if (KEY(B_BUTTON))
        UiExit();
    else if (KEY(SELECT_BUTTON))
        UiScene(ST_RULES);
    else if (h)
    {
        UI.rule = 1 + UiNext(UI.rule - 1, h, EBT_RULES);
        GATE.division = 0;
        UiRedraw();
    }
    else if (UiVertical())
    {
        GATE.division = UiNext(GATE.division, UiVertical(), EbtFindRule(UI.rule)->divisions);
        UiRedraw();
    }
    else if (KEY(A_BUTTON))
    {
        if (EbtUnlocked(EbtRoute(), EbtGateKey()))
            UiRegister();
        else
            UiNote(ET_PREV_DIV, ST_CUP);
    }
}

static void FreeInput(void)
{
    s8 h = UiHorizontal() ? UiHorizontal() : UiShoulders();
    if (KEY(B_BUTTON))
        UiExit();
    else if (KEY(START_BUTTON) || (KEY(A_BUTTON) && GATE.cursor == 4))
    {
        if (GATE.rival)
            UiRegister();
    }
    else if (UiVertical())
    {
        GATE.cursor = UiNext(GATE.cursor,UiVertical(),5);
        UiRedraw();
    }
    else if (h || KEY(A_BUTTON))
    {
        if (!h)
            h = 1;
        switch (GATE.cursor)
        {
        case 0:
            UI.rule = 1 + UiNext(UI.rule - 1,h,EBT_RULES);
            GATE.rival = 0;
            SelectRival(1);
            break;
        case 1: SelectRival(h); break;
        case 2: GATE.difficulty = UiNext(GATE.difficulty,h,6); break;
        case 3: GATE.arena = UiNext(GATE.arena,h,10); break;
        }
        UiRedraw();
    }
}

void UiGateInput(void)
{
    s8 h;
    switch (UI.scene)
    {
    case ST_CUP: CupInput(); break;
    case ST_TOWER:
    case ST_FANG:
    case ST_ROUTE: UiTourInput(); break;
    case ST_ENDING: UiEndingInput(); break;
    case ST_FREE: FreeInput(); break;
    case ST_RULES:
        if (KEY(A_BUTTON | B_BUTTON | SELECT_BUTTON))
            UiScene(ST_CUP);
        break;
    case ST_RECORDS:
        h = UiShoulders() ? UiShoulders() : UiHorizontal() ? UiHorizontal() : UiVertical();
        if (KEY(B_BUTTON))
            UiExit();
        else if (KEY(A_BUTTON))
            UiScene(ST_STATS);
        else if (h)
        {
            GATE.record = UiNext(GATE.record,h,EBT_EVENTS);
            UiRedraw();
        }
        break;
    case ST_STATS:
        if (KEY(A_BUTTON | B_BUTTON))
            UiScene(ST_RECORDS);
        else if ((UiShoulders() || UiHorizontal()) && EbtCleared(0, EBT_FINAL))
        {
            GATE.route ^= 1;
            UiRedraw();
        }
        break;
    }
}
