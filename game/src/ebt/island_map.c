#include "global.h"
#include "ebt_ui.h"
#include "ebt_archive.h"
#include "bg.h"
#include "constants/rgb.h"
#include "palette.h"
#include "util.h"
#include "ebt_settings.h"
#include "window.h"

// Clockwise from the stadium. Direct links follow the paths across the bay.
enum { STADIUM, MINE, TOWER, DOJO, GALLERY, FERRY, DESK, PAVILION, DESTINATIONS };

struct Destination
{
    u8 x, y, left, right, up, down;
    u16 name;
    void (*enter)(void);
};

static void Profile(void)
{
    UiOpen(ST_PROFILE);
}

static const struct Destination sPlaces[DESTINATIONS] =
{
    [STADIUM]  = { 69, 41, DESK,     MINE,     STADIUM, FERRY,   ET_MAP_STADIUM, EbtOpenCups},
    [MINE]     = {104, 41, STADIUM,  TOWER,    MINE,    FERRY,   ET_MAP_STEELIX, EbtOpenRental},
    [TOWER]    = {174, 36, MINE,     DOJO,     TOWER,   GALLERY, ET_TOWER,       EbtOpenTower},
    [DOJO]     = {202, 62, GALLERY,  DOJO,     TOWER,   FERRY,   ET_MAP_DOJO,    EbtOpenFree},
    [GALLERY]  = {161, 61, MINE,     DOJO,     TOWER,   FERRY,   ET_MAP_GALLERY, EbtOpenRecords},
    [FERRY]    = {108, 94, STADIUM,  GALLERY,  MINE,    FERRY,   ET_MAP_FERRY,   EbtOpenRoute},
    [DESK]     = { 48, 42, PAVILION, STADIUM,  DESK,    FERRY,   ET_MAP_DESK,    Profile},
    [PAVILION] = { 19, 42, PAVILION, DESK,     PAVILION,FERRY,   ET_MAP_SEVIPER, EbtOpenFang}
};

// BG1 uses blocks 2 and 3 up to byte 59648, screen block 30. BG0 keeps
// palette 0 and the transparent foreground with the pins and captions.
#define MAP_LAYOUT (32 * 14 * 2)
#define MAP_PALETTE (240 * 2)
#define MAP_IMAGE (240 * 112)
#define MAP_STRIDE (MAP_PALETTE + MAP_IMAGE)
static const u32 sAtlas[] = INCBIN_U32("data/ebt/stage/island_map.bin");
typedef char check_map_size[sizeof(sAtlas) == MAP_LAYOUT + 2 * MAP_STRIDE ? 1 : -1];

static EWRAM_DATA u8 sLoadedRoute = 0;
static EWRAM_DATA u8 sPulse = 0;

void UiMapReset(void)
{
    // Battle entry can replace all VRAM. The next visit must reload it.
    sLoadedRoute = 0;
}

void EbtOpenMap(void)
{
    UiOpen(ST_MAP);
}

void UiMapPulse(void)
{
    static const u8 glow[] = {3,4,5,6,7,6,5,4};
    u8 light = PREF(FLASH) ? 5 : glow[(sPulse++ >> 3) & 7];
    BlendPalette(128 + UI.destination * 16, 16, light, RGB(31,29,13));
}

static void Landscape(u8 route)
{
    const u8 *image = (const u8 *)sAtlas + MAP_LAYOUT + route * MAP_STRIDE;
    if (sLoadedRoute != route + 1)
    {
        ChangeBgX(1, 0, BG_COORD_SET);
        ChangeBgY(1, 0, BG_COORD_SET);
        LoadBgTilemap(1, sAtlas, MAP_LAYOUT, 0);
        LoadBgTiles(1, image + MAP_PALETTE, MAP_IMAGE, 0);
        sLoadedRoute = route + 1;
    }
    LoadPalette(image, 16, MAP_PALETTE);
    ShowBg(1);
    sPulse = 0;
}

static void Pin(u8 index)
{
    const struct Destination *p = &sPlaces[index];
    u8 x = p->x, y = p->y;
    u8 i;
    if (index != UI.destination)
    {
        for (i = 0; i < 5; i++)
        {
            u8 half = i < 3 ? i : 4 - i;
            UiBox(x-half-1, y+i, half*2+3, 1, I_INK);
            UiBox(x-half, y+i, half*2+1, 1, I_WHITE);
        }
        UiBox(x, y+2, 1, 1, I_TEAL);
        return;
    }
    // Gold arrow with a dark outline, pointing at the actual doorway.
    for (i = 0; i < 7; i++)
        UiBox(x-i-1, y+i, i*2+3, 2, I_INK);
    for (i = 0; i < 7; i++)
        UiBox(x-i, y+i+1, i*2+1, 1, I_GOLD);
    UiBox(x-7,y+8,15,1,I_INK);
    UiBox(x-3,y+8,7,5,I_INK);
    UiBox(x-2,y+7,5,5,I_GOLD);
    UiBox(x-2,y+7,1,4,I_SAND);
    for (i=0; i<6; i++)
        UiBox(x-i,y+i+1,1,1,I_WHITE);
}

static void Marks(u8 first, u8 last, const u8 *label)
{
    u8 i, count = 0;
    for (i = first; i < last; i++)
    {
        u8 x = 233 - (last-i)*8;
        bool8 won = EbtCleared(EbtRoute(), i);
        u8 fill = won ? I_GOLD : I_BLUE;
        UiBox(x+1, 131, 5, 9, I_INK);
        UiBox(x, 133, 7, 5, I_INK);
        UiBox(x+1, 133, 5, 4, fill);
        UiBox(x+2, 132, 3, 6, fill);
        UiBox(x+3, 138, 1, 1, fill);
        UiBox(x+2, 132, 3, 1, won ? I_WHITE : I_GRAY);
        UiBox(x+1, 133, 1, 2, won ? I_SAND : I_GRAY);
        count += won;
    }
    UiRight(201,114,I_ICE,label);
    UiRatio(233,114,I_SAND,count,last-first);
}

static void Details(u8 route)
{
    u8 i, j, count = 0;
    const u8 *caption = NULL, *status = NULL;
    UiBold(9,112,I_WHITE,EbtText(sPlaces[UI.destination].name));
    switch (UI.destination)
    {
    case STADIUM:
        caption = L(MAP_CUPS);
        Marks(0, EBT_CUP_COUNT, L(TITLES));
        break;
    case TOWER:
        caption = EbtCleared(route,EBT_LEAGUE) ? L(MAP_LEAGUE_WON)
                : EbtUnlocked(route,EBT_LEAGUE) ? L(MAP_LEAGUE_OPEN) : L(MAP_LEAGUE_LOCK);
        Marks(EBT_CUP_COUNT, EBT_LEAGUE, L(INSIGNIA));
        break;
    case MINE:
        caption = L(MAP_TEAM);
        for (i = 1; i <= EBT_RULES; i++)
            for (j = 0; j < EBT_MODELS; j++)
                count += EbtModelName(i,j) != NULL;
        UiRight(197,129,I_ICE,L(MAP_MODELS));
        UiRatio(233,129,I_SAND,count,EBT_RULES*EBT_MODELS);
        break;
    case GALLERY:
        caption = L(MAP_RECORDS);
        UiRight(197,129,I_ICE,L(TITLES));
        UiRatio(233,129,I_SAND,EbtTrophyCount(route),EBT_EVENTS);
        break;
    case PAVILION:
        caption = L(FANG);
        status = EbtCleared(route,EBT_FINAL) ? L(MAP_FINAL_WON)
               : EbtUnlocked(route,EBT_FINAL) ? L(MAP_AVAILABLE) : L(MAP_CLOSED);
        break;
    case FERRY:
        caption = L(MAP_TRAVEL);
        status = EbtCleared(0,EBT_FINAL) ? L(MAP_NIGHT_OPEN) : L(MAP_NIGHT_LOCK);
        break;
    case DOJO:
        caption = L(MAP_FREE);
        status = L(MAP_ARENAS);
        break;
    case DESK:
        caption = L(MAP_PROFILE);
        status = gSaveBlock2Ptr->playerName;
        break;
    }
    UiPrint(9,129,I_MINT,caption);
    if (status)
        UiRight(233,129,I_SAND,status);
}

void UiMapDraw(void)
{
    u8 i, route = EbtRoute();
    Landscape(route);
    FillWindowPixelBuffer(0, PIXEL_FILL(I_CLEAR));
    UiBox(0,112,240,32,I_DARK);
    UiFooter(L(MAP_HINT));
    for (i = 0; i < DESTINATIONS; i++)
        Pin(i);
    UiCard(3,2,52,15,I_INK);
    UiBox(8,6,5,7,route ? I_ICE : I_GOLD);
    UiBox(7,7,7,5,route ? I_ICE : I_GOLD);
    if (route)
    {
        UiBox(10,5,5,5,I_INK);
        UiBox(11,10,3,1,I_INK);
        UiBox(14,6,1,1,I_WHITE);
    }
    else
    {
        UiBox(9,8,3,3,I_SAND);
        UiBox(10,4,1,1,I_SAND);
        UiBox(10,14,1,1,I_SAND);
        UiBox(5,9,1,1,I_SAND);
        UiBox(15,9,1,1,I_SAND);
    }
    UiCenter(35,2,route ? I_ICE : I_SAND,EbtText(ET_ROUTE_DAY+route));
    UiBox(0,111,240,1,I_TEAL);
    UiBox(0,112,4,32,I_GOLD);
    Details(route);
}

void UiMapInput(void)
{
    const struct Destination *p = &sPlaces[UI.destination];
    u8 next = UI.destination;
    if (KEY(B_BUTTON | R_BUTTON))
        UiExit();
    else if (KEY(A_BUTTON))
    {
        UI.fromMap = TRUE;
        HideBg(1);
        p->enter();
    }
    else
    {
        s8 h = UiHorizontal(), v = UiVertical();
        if (h)
            next = h < 0 ? p->left : p->right;
        else if (v)
            next = v < 0 ? p->up : p->down;
        if (next != UI.destination)
        {
            UI.destination = next;
            UiRedraw();
        }
    }
}
