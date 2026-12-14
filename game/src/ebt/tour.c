#include "global.h"
#include "ebt_settings.h"
#include "ebt_ui.h"
#include "ebt_archive.h"
#include "constants/trainers.h"

static const u16 sCupSongs[4][2] =
{
    {MUS_B_DOME, MUS_VS_TRAINER}, {MUS_B_PALACE, MUS_VS_RIVAL},
    {MUS_B_FACTORY, MUS_VS_GYM_LEADER}, {MUS_B_PYRAMID_TOP, MUS_VS_FRONTIER_BRAIN}
};

static const u16 sFloorSongs[10][2] =
{
    {MUS_OCEANIC_MUSEUM, MUS_VS_AQUA_MAGMA}, {MUS_B_PALACE, MUS_VS_RIVAL},
    {MUS_VICTORY_ROAD, MUS_VS_REGI}, {MUS_B_FACTORY, MUS_RG_VS_GYM_LEADER},
    {MUS_B_PYRAMID, MUS_VS_AQUA_MAGMA_LEADER}, {MUS_MT_PYRE, MUS_VS_MEW},
    {MUS_MT_PYRE_EXTERIOR, MUS_RG_VS_LEGEND}, {MUS_B_PIKE, MUS_RG_VS_MEWTWO},
    {MUS_ENCOUNTER_CHAMPION, MUS_VS_ELITE_FOUR}, {MUS_CAVE_OF_ORIGIN, MUS_RG_VS_DEOXYS}
};

static u16 TourMusic(bool8 battle)
{
    if (RUN.mode == EBT_FREE)
        return battle ? MUS_RG_VS_TRAINER : MUS_B_ARENA;
    if (RUN.mode == EBT_CUP)
        return sCupSongs[RUN.ruleId-1][battle];
    if (battle && RUN.division < 9 && RUN.round+1 == SERIES.length)
        return RUN.division == 8 ? MUS_RG_VS_CHAMPION : MUS_VS_CHAMPION;
    return sFloorSongs[RUN.division][battle];
}

u16 EbtTourMusic(bool8 battle)
{
    u16 music = TourMusic(battle);
    return battle ? EbtMusicChoice(music, FALSE) : music;
}

static u8 CountTitles(u8 from, u8 to)
{
    u8 i, count = 0;
    for (i = from; i < to; i++)
        count += EbtCleared(EbtRoute(),i);
    return count;
}

const u8 *EbtPrizeLabel(void)
{
    u8 key = EbtGateKey();
    if (key == EBT_FINAL)
        return L(FANG_WON);
    if (GATE.newTitle)
    {
        if (EbtUnlocked(RUN.route,EBT_FINAL))
            return L(SHINE);
        if (key < EBT_CUP_COUNT && GATE.division+1 < EbtFindRule(UI.rule)->divisions)
            return L(OPENED);
        if (key >= EBT_CUP_COUNT && key < EBT_LEAGUE && EbtUnlocked(RUN.route,EBT_LEAGUE))
            return L(LEAGUE_READY);
    }
    return key < EBT_CUP_COUNT ? L(CELEBRATE) : L(TOWER_MARK);
}

static void SelectFloor(u8 division)
{
    GATE.division = division;
    UI.rule = gEbtStages[EBT_CUP_COUNT+division].rule;
}

static void TowerGate(bool8 final)
{
    memset(&GATE,0,sizeof(GATE));
    GATE.mode = EBT_CHAMPIONS;
    GATE.route = EbtRoute();
    UI.start = 1;
    UI.target = EBT_ROSTER;
    SelectFloor(final ? 9 : 0);
    UiOpen(EbtGateHome());
}

void EbtOpenTower(void) { TowerGate(FALSE); }
void EbtOpenFang(void) { TowerGate(TRUE); }

void EbtOpenRoute(void)
{
    GATE.route = EbtRoute();
    UiOpen(ST_ROUTE);
}

static void DrawTower(void)
{
    u8 key = EbtGateKey();
    u8 i;
    const struct EbtStage *s = &gEbtStages[key];
    const struct EbtRival *leader = EbtRival(s->first[EbtRoute()] + s->rounds - 1);
    bool8 open = EbtUnlocked(EbtRoute(),key);
    UiBegin(L(TOWER),EbtText(ET_ROUTE_DAY+EbtRoute()),L(TOWER_HINT));
    for (i = 0; i < 9; i++)
    {
        bool8 on = i == GATE.division;
        bool8 won = EbtCleared(EbtRoute(),EBT_CUP_COUNT+i);
        UiCard(5+i*26,20,22,16,on ? I_GOLD : won ? I_TEAL : I_ROW);
        UiNumber(19+i*26,21,on ? I_INK : I_WHITE,i+1);
        if (won)
            UiBox(9+i*26,33,14,2,I_MINT);
    }
    UiCard(5, 40, 230, 77, I_ROW);
    UiCard(9, 44, 69, 69, key == EBT_LEAGUE ? I_SHADE : I_BAY);
    if (open && leader)
        UiTrainer(leader->look,43,78);
    else
        UiCenter(43,70,I_GRAY,L(LOCKED));
    UiBold(85,42,I_MINT,EbtStageName());
    UiPrint(85,63,I_SAND,EbtText(ET_FLOOR_0 + GATE.division));
    UiPrint(85,81,I_WHITE,EbtRuleName(UI.rule));
    if (open && leader)
    {
        UiPrint(85,98,I_GRAY,L(BOSS));
        UiRight(225,98,I_ICE,leader->name);
    }
    else
        UiRatio(225,98,I_ICE,CountTitles(10,18),8);
    UiCenter(120,123,I_SAND,!open ? L(TOWER_GATE) : key == EBT_LEAGUE ? L(TOWER_FIVE) : L(TOWER_GROUP));
}

static void DrawFang(void)
{
    bool8 open = EbtUnlocked(EbtRoute(),EBT_FINAL);
    UiBegin(L(FANG),EbtText(ET_ROUTE_DAY+EbtRoute()),open ? L(FANG_HINT) : L(BACK_HINT));
    UiCard(5, 21, 230, 87, I_ROW);
    UiCard(10,26,75,77,I_INK);
    UiFang(23,39,EbtRoute());
    UiPrint(96,28,I_WHITE,L(FANG_CUPS));
    UiRatio(223,28,I_SAND,CountTitles(0,10),10);
    UiPrint(96,48,I_WHITE,L(FANG_TOWER));
    UiRatio(223,48,I_SAND,CountTitles(10,18),8);
    UiPrint(96,68,I_WHITE,L(FANG_LEAGUE));
    UiRatio(223,68,I_SAND,EbtCleared(EbtRoute(),EBT_LEAGUE),1);
    UiPrint(96,87,I_MINT,EbtRuleName(UI.rule));
    UiNumber(223,87,I_ICE,100);
    UiCenter(120,119,open ? I_MINT : I_SAND,open ? L(FANG_ENTRY) : L(FANG_GATE));
}

static void DrawRoute(void)
{
    u8 i;
    bool8 open = EbtCleared(0,EBT_FINAL);
    UiBegin(L(SELECT_ROUTE),gSaveBlock2Ptr->playerName,open ? L(ROUTE_HINT) : L(BACK_HINT));
    for (i = 0; i < 2; i++)
    {
        u8 x = 6 + 118*i;
        u8 j;
        UiCard(x,22,110,93,i == GATE.route ? I_GOLD : I_ROW);
        UiBox(x+3,25,104,57,i ? I_INK : I_CYAN);
        UiBox(x+3,52,104,10,i ? I_DARK : I_MINT);
        if (i)
            for (j = 0; j < 18; j++)
                UiBox(x+6+(j*29)%99,27+(17*j)%30,1,1,I_WHITE);
        else
            for (j=0; j<3; j++)
            {
                UiBox(x+5+j*35,34+6*j,21,1,I_ICE);
                UiBox(x+13+j*35,32+6*j,8,2,I_ICE);
            }
        UiOrb(x+55,32,i);
        for (j = 0; j < 5; j++)
        {
            UiBox(x+3,62+j*4,104,4,i ? I_BAY : I_TEAL);
            UiBox(x+43+j*2+(j%3)*2,62+j*4,23-j*3,1,i ? I_ICE : I_SAND);
            UiBox(x+8+j*4,64+j*4,10,1,I_CYAN);
            UiBox(x+80-(j%3)*5,64+j*4,14,1,I_CYAN);
        }
        for (j = 0; j < 8; j++)
        {
            UiBox(x+3+j*4,50+j+3*(j%2),4,17-j-3*(j%2),i?I_DARK:I_BAY);
            UiBox(x+79+j*3,61-j-(j%3),7,8+j+(j%3),i?I_DARK:I_BAY);
        }
        UiCenter(x+55,84,i == GATE.route ? I_INK : I_WHITE,EbtText(ET_ROUTE_DAY+i));
        UiRatio(x+67,99,i == GATE.route ? I_INK : I_MINT,EbtTrophyCount(i),EBT_EVENTS);
    }
    UiCenter(120,123,I_ICE,open ? EbtText(ET_ROUTE_1+GATE.route) : L(ROUTE_GATE));
}

void UiTourDraw(void)
{
    if (UI.scene == ST_TOWER)
        DrawTower();
    else if (UI.scene == ST_ROUTE)
        DrawRoute();
    else
        DrawFang();
}

void UiTourInput(void)
{
    s8 h = UiShoulders() ? UiShoulders() : UiHorizontal() ? UiHorizontal() : UiVertical();
    if (KEY(B_BUTTON))
        UiExit();
    else if (UI.scene == ST_ROUTE)
    {
        if (KEY(A_BUTTON))
        {
            EbtSetRoute(GATE.route);
            UiExit();
        }
        else if (h && EbtCleared(0,EBT_FINAL))
        {
            GATE.route ^= 1;
            UiRedraw();
        }
    }
    else if (KEY(A_BUTTON))
    {
        if (EbtUnlocked(EbtRoute(),EbtGateKey()))
            UiRegister();
        else if (UI.scene == ST_TOWER)
            UiNote(ET_TOWER_GATE, ST_TOWER);
        else
            UiExit();
    }
    else if (h && UI.scene == ST_TOWER)
    {
        SelectFloor(UiNext(GATE.division,h,9));
        UiRedraw();
    }
}
