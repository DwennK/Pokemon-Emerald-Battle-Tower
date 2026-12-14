#include "global.h"
#include "ebt_ui.h"
#include "ebt_archive.h"
#include "constants/trainers.h"

static const u8 sGame[] = _("EMERALD BATTLE TOWER");
static const u8 sSource[] = _("pret / pokeemerald");
static const u8 sStudio[] = _("GAME FREAK");

void UiFang(u8 x, u8 y, bool8 night)
{
    u8 i;
    u8 core = night ? I_ICE : I_SAND;
    u8 edge = night ? I_CYAN : I_GOLD;
    // Curved enamel fang, two gold collars and an inset stone.
    for (i = 0; i < 38; i++)
    {
        u8 left = x + 20 - i*i/72;
        u8 w = 22 - (i*21)/38;
        UiBox(left,y+12+i,w+2,1,edge);
        UiBox(left+1,y+12+i,w,1,core);
        if (w >= 6)
        {
            UiBox(left+2,y+12+i,2,1,I_WHITE);
            UiBox(left+w-3,y+12+i,3,1,edge);
        }
    }
    for (i = 0; i < 12; i++)
    {
        u8 w = i < 6 ? 9+i : 15;
        UiBox(x+31-w,y+1+i,w*2,1,i%4==0 ? I_GOLD : core);
    }
    for (i = 0; i < 11; i++)
    {
        u8 w = i < 6 ? i : 10-i;
        UiBox(x+31-w,y+5+i,2*w+1,1,night ? I_MINT : I_RED);
    }
    UiBox(x+30,y+7,2,3,I_WHITE);
    UiBox(x+7,y+6,1,9,core);
    UiBox(x+3,y+10,9,1,core);
    UiBox(x+41,y+36,1,5,I_WHITE);
    UiBox(x+39,y+38,5,1,I_WHITE);
}

void UiEndStory(void)
{
    GATE.cursor = 0;
    PlayNewMapMusic(MUS_CREDITS);
    UiScene(ST_ENDING);
}

// Row lengths for a disk of radius 11. A second offset arc cuts a crescent
// without painting over the sky behind it.
void UiOrb(u8 x, u8 y, bool8 night)
{
    static const u8 radius[23] = {3,5,7,8,9,10,10,11,11,11,11,11,11,11,11,11,10,10,9,8,7,5,3};
    u8 i;
    for (i = 0; i < 23; i++)
    {
        u8 w = radius[i];
        u8 n = w*2+1;
        if (night && i < 18)
            n = min(n, 8 + w - radius[i+5]);
        UiBox(x-w,y+i,n,1,night ? I_ICE : i < 14 ? I_SAND : I_GOLD);
        if (i > 1 && i < 14 && n > 2)
            UiBox(x-w+1,y+i,1,1,I_WHITE);
    }
    if (night)
    {
        UiBox(x+7,y+6,1,7,I_WHITE);
        UiBox(x+5,y+9,5,1,I_WHITE);
    }
    else
    {
        UiBox(x-12,y+16,27,1,I_SAND);
        UiBox(x-17,y+18,24,1,I_GOLD);
    }
}

static void Horizon(void)
{
    u8 i;
    // The sea is seen from the garden at dusk, then just before dawn.
    UiBox(0,17,240,23,I_INK);
    UiBox(0,40,240,14,I_DARK);
    UiBox(0,54,240,12,I_BAY);
    UiBox(0,66,240,7,RUN.route ? I_GOLD : I_CYAN);
    for (i = 0; i < 44; i++)
    {
        u8 x = (7 + 37*i)%238;
        u8 y = 19 + (13*i)%40;
        UiBox(x,y,1,1,i%3 ? I_ICE : I_SAND);
        if (!(i%5) && x>2)
        {
            UiBox(x-1,y,3,1,I_WHITE);
            UiBox(x,y-1,1,3,I_WHITE);
        }
    }
    UiOrb(177,43,!RUN.route);
    // Distant headland and scattered lanterns.
    for (i = 0; i < 19; i++)
    {
        u8 h = 2+(i*3%5) + i*i/64;
        UiBox(145+i*5,73-h,5,h,I_DARK);
        if (i%2)
            UiBox(146+i*5,71-h,1,1,I_GOLD);
    }
    UiBox(0,73,240,24,I_BAY);
    UiBox(0,84,240,11,I_DARK);
    for (i = 0; i < 6; i++)
    {
        u8 x = 156+i*2+(i%3)*3;
        UiBox(x,73+i*4,38-i*4,1,RUN.route ? I_GOLD : I_ICE);
        UiBox(x-6,75+i*4,7,1,I_TEAL);
        UiBox(89+(29*i)%140,75+i*3,11,1,I_CYAN);
    }
    for (i = 0; i < 17; i++)
        UiBox(67+i*5,43-i/3,5,1+(i/3)*2,i<8 ? I_SAND : I_GOLD);
    // Banded light tower, dark lee side, gallery, cap and tiny windows.
    for (i = 0; i < 31; i++)
    {
        u8 w = 6+i/7;
        UiBox(54-w,47+i,2*w,1,I_INK);
        UiBox(55-w,47+i,w,1,i%14<6 ? I_SHADE : I_CYAN);
        UiBox(55,47+i,w-2,1,i%14<6 ? I_RED : I_ICE);
    }
    UiBox(44,37,21,10,I_INK);
    UiBox(46,38,17,7,I_SAND);
    UiBox(54,38,6,7,I_WHITE);
    UiBox(49,38,1,7,I_GOLD);
    UiBox(60,38,1,7,I_GOLD);
    UiBox(42,45,25,2,I_CYAN);
    UiBox(41,36,27,2,I_RED);
    for (i=0;i<6;i++)
        UiBox(53-i*2,30+i,3+4*i,1,i>3 ? I_SHADE : I_RED);
    UiBox(54,26,1,5,I_GRAY);
    UiBox(55,26,7,3,I_RED);
    UiBox(52,54,3,5,I_INK);
    UiBox(53,55,1,3,I_SAND);
    UiBox(52,69,6,8,I_INK);
    UiBox(53,70,4,7,I_GOLD);
    UiBox(38,76,33,3,I_INK);
    for (i=0;i<14;i++)
    {
        u8 h = 4+(i*7%5)+(13-i)/2;
        UiBox(i*6,88-h,6,h,I_INK);
        UiBox(i*6,88-h,5,1,I_CYAN);
        if (i%2)
            UiBox(6*i+1,89+i%4,8,1,I_CYAN);
    }
}

void UiEndingDraw(void)
{
    u8 page = GATE.cursor;
    UiBegin(page==0 ? L(EPILOGUE) : L(CREDITS_TITLE), NULL, page==4 ? L(SAVE_HINT) : L(FINISH_HINT));
    if (page == 0)
    {
        Horizon();
        UiCenter(120,103,I_WHITE,RUN.route ? L(DAYBREAK) : L(MOONRISE));
        UiCenter(120,122,I_SAND,L(FINISH_LOG));
    }
    else if (page == 1)
    {
        UiCard(5,20,230,85,I_BAY);
        UiTrainer(gSaveBlock2Ptr->playerGender ? FACILITY_CLASS_MAY : FACILITY_CLASS_BRENDAN,53,62);
        UiPrint(100,31,I_MINT,L(CREDIT_WINNER));
        UiBold(100,51,I_SAND,gSaveBlock2Ptr->playerName);
        UiPrint(100,75,I_WHITE,EbtText(ET_FANG_SUN+RUN.route));
        UiRibbon(EBT_ROSTER);
    }
    else if (page == 2)
    {
        UiCenter(120,23,I_MINT,L(CREDIT_GAME));
        UiCenter(120,40,I_WHITE,sGame);
        UiCenter(120,63,I_MINT,L(CREDIT_SOURCE));
        UiCenter(120,80,I_WHITE,sSource);
        UiCenter(120,103,I_MINT,L(CREDIT_BASE));
        UiCenter(120,120,I_WHITE,sStudio);
    }
    else if (page == 3)
    {
        UiFang(95,29,RUN.route);
        UiCenter(120,92,I_SAND,L(CREDIT_PLAYER));
        UiCenter(120,112,I_ICE,RUN.route ? L(FINISH_BOTH) : L(CREDIT_WORLD));
    }
    else
    {
        UiCard(5,24,230,75,I_BAY);
        UiCenter(120,32,I_SAND,RUN.route ? L(OPEN_BOTH) : L(MOON_OPEN));
        UiCenter(120,53,I_WHITE,L(SWAP_HELP));
        UiCenter(120,75,I_MINT,L(CREDIT_WORLD));
        UiRibbon(EBT_ROSTER);
    }
}

void UiEndingInput(void)
{
    if (GATE.cursor < 4)
    {
        if (KEY(START_BUTTON))
            GATE.cursor = 4;
        else if (KEY(A_BUTTON | B_BUTTON) || ++UI.held >= 200)
            GATE.cursor++;
        else
            return;
        UiScene(ST_ENDING);
    }
    else if (KEY(START_BUTTON))
        UiSave(ST_ENDING);
    else if (KEY(A_BUTTON | B_BUTTON))
        UiExit();
}
