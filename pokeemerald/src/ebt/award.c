#include "global.h"
#include "ebt_event.h"
#include "ebt_ui.h"
#include "ebt_archive.h"

// Two pixels per step. The handles, enamel, glints and base use the panel palette.
void UiTrophy(u8 x, u8 y, u8 kind)
{
    u8 i;
    u8 metal = kind > 4 ? I_CYAN : I_GOLD;
    u8 light = kind > 4 ? I_ICE : I_SAND;
    static const u8 enamelColors[] = {I_RED, I_ICE, I_MINT, I_GOLD};
    u8 enamel = enamelColors[(kind-1)%4];
    UiBox(x+21,y+30,8,12,metal);
    UiBox(x+23,y+32,3,10,light);
    UiBox(x+16,y+41,18,4,metal);
    UiBox(x+10,y+44,30,7,I_SHADE);
    UiBox(x+8,y+50,34,3,I_INK);
    UiBox(x+15,y+45,20,5,light);
    UiBox(x+19,y+47,12,1,metal);
    for (i = 0; i < 2; i++)
    {
        u8 side = x + 36 * i;
        UiBox(side+1,y+7,12,4,metal);
        UiBox(side+2,y+7,10,1,light);
        UiBox(side+(i?10:1),y+9,3,10,metal);
        UiBox(side+(i?8:3),y+18,3,4,metal);
        UiBox(side+(i?3:5),y+21,6,3,metal);
    }
    for (i = 0; i < 14; i++)
    {
        u8 inset = i < 5 ? 0 : (i-4)*(i-4)/8;
        UiBox(x+9+inset,y+5+2*i,32-2*inset,2,metal);
        UiBox(x+11+inset,y+5+2*i,23-2*inset,2,light);
        UiBox(x+12+inset,y+5+2*i,3,2,i < 9 ? I_WHITE : light);
    }
    UiBox(x+6,y,38,5,metal);
    UiBox(x+7,y,36,2,I_WHITE);
    UiBox(x+9,y+3,32,1,light);
    UiBox(x+12,y+5,26,2,I_SHADE);
    for (i = 0; i < 9; i++)
    {
        u8 w = i < 5 ? i : 8-i;
        UiBox(x+24-w*2,y+9+i*2,2+w*4,2,metal);
        if (w)
            UiBox(x+26-w*2,y+9+i*2,w*4-2,2,enamel);
    }
    if (kind > 4)
    {
        UiBox(x+15,y+45,20,5,I_CYAN);
        UiBox(x+19,y+47,12,1,I_ICE);
        UiBox(x+25,y+10,1,14,I_INK);
        UiBox(x+22,y+17,7,1,I_INK);
        UiBox(x+24,y+15,3,5,I_WHITE);
    }
    UiBox(x+23,y+13,3,3,I_WHITE);
}

void UiAward(void)
{
    u8 i;
    UiBegin(EbtPrizeLabel(), gSaveBlock2Ptr->playerName, L(AWARD_HINT));
    for (i = 0; i < 33; i++)
    {
        u8 x = (i*37 + 13) % 228;
        u8 y = 22 + (i*23) % 61;
        if (x < 84 || x > 154)
        {
            UiBox(x+3,y,3,2,i%3 ? I_MINT : I_RED);
            UiBox(x+4,y+2,1,2,i%3 ? I_TEAL : I_SAND);
        }
    }
    UiCard(86,20,68,64,I_ROW);
    if (EbtGateKey() == EBT_FINAL)
        UiFang(95,25,RUN.route);
    else
        UiTrophy(95,25,UI.rule + 4*RUN.route);
    UiCenter(120,89,I_SAND,EbtGateKey() == EBT_FINAL ? EbtText(ET_FANG_SUN+RUN.route) : EbtStageName());
    UiRibbon(EBT_ROSTER);
}
