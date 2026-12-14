#include "global.h"
#include "ebt_archive.h"
#include "ebt_coast.h"
#include "fieldmap.h"
#include "palette.h"
#include "sound.h"
#include "constants/songs.h"

// The two connected layouts share one continuous 105 x 56 cell landscape.
// Each 16 px cell is four consecutive 4 bpp tiles. Tile zero stays blank.
// A 16 x 15 ring uses tiles 4..963, leaving the original door slots free.
// Each member holds an index into the bank, with the high bit for animation.
#define WIDTH 105
#define HEIGHT 56
#define EAST_START 58
#define CELLS 240
#define CELL_BYTES (4 * TILE_SIZE_4BPP)
#define ANIMATED 0x8000
#define OFFSET(slot) ((u16 *)(BG_CHAR_ADDR(0) + ((slot) + 1) * CELL_BYTES))
#define CONFETTI 964

static const u16 sDayPalette[] = INCBIN_U16("data/ebt/coast/sun.pal.bin");
static const u16 sNightPalette[] = INCBIN_U16("data/ebt/coast/moon.pal.bin");
static const u16 sDayIndex[] = INCBIN_U16("data/ebt/coast/sun.index.bin");
static const u16 sNightIndex[] = INCBIN_U16("data/ebt/coast/moon.index.bin");
static const u32 sDayTiles[] = INCBIN_U32("data/ebt/coast/sun.tiles.bin");
static const u32 sNightTiles[] = INCBIN_U32("data/ebt/coast/moon.tiles.bin");
static const u32 sConfetti[] = INCBIN_U32("data/ebt/coast/confetti.bin");

static EWRAM_DATA u16 sIndex[CELLS] = {0};
static EWRAM_DATA u16 sTick = 0;
static EWRAM_DATA u8 sTitles = 0;
static EWRAM_DATA bool8 sConcert = FALSE;

bool8 EbtOnCoast(void)
{
    const struct WarpData *loc = &gSaveBlock1Ptr->location;
    return loc->mapGroup == MAP_GROUP(MAP_EBT_ISLAND)
        && (loc->mapNum == MAP_NUM(MAP_EBT_ISLAND) || loc->mapNum == MAP_NUM(MAP_EBT_EAST));
}

u16 EbtSupport(void)
{
    if (EbtCleared(EbtRoute(), EBT_FINAL))
        return 2;
    return EbtTrophyCount(EbtRoute()) != 0;
}

// Field palettes 13..15, object palettes and interior scenes are untouched.
void EbtIslandLight(u16 offset, u16 count)
{
    const u16 *colors;
    if (!EbtOnCoast() || offset + count > 13 * 16)
        return;
    colors = EbtRoute() ? sNightPalette : sDayPalette;
    LoadPalette(colors + offset, offset, count * sizeof(u16));
}

void EbtResetCoast(void)
{
    CpuFastFill(0, (void *)BG_CHAR_ADDR(0), TILE_SIZE_4BPP);
    CpuFill16(0, sIndex, sizeof(sIndex));
    sTitles = EbtTrophyCount(EbtRoute());
    sTick = 0;
    sConcert = FALSE;
    CpuFastCopy(sConfetti, OFFSET(CELLS), 4 * CELL_BYTES);
}

static const u16 *Graphic(u16 id, u16 tick)
{
    const u32 *bank = EbtRoute() ? sNightTiles : sDayTiles;
    if (id & ANIMATED)
        id = (id & ~ANIMATED) + ((tick >> 4) & 7);
    return (const u16 *)(bank + id * (CELL_BYTES / 4));
}

bool8 EbtCoastBlock(int x, int y, u16 *tiles)
{
    const u16 *index;
    u16 slot, cell, palette, top = 0;
    u8 i;
    // A spare sixteenth row is maintained by the camera outside the LCD.
    // Its slot belongs to the first row. Never evict that row while panning.
    if (y >= gSaveBlock1Ptr->pos.y + 15)
        return FALSE;
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;
    if (gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_EBT_EAST))
        x += EAST_START;
    slot = ((y + 15) % 15) * 16 + (x & 15);
    cell = ((unsigned)x >= WIDTH || (unsigned)y >= HEIGHT) ? 0 : y * WIDTH + x;
    index = (EbtRoute() ? sNightIndex : sDayIndex) + 2 * cell;
    palette = index[1];
    sIndex[slot] = index[0];
    CpuFastCopy(Graphic(index[0], sTick), OFFSET(slot), CELL_BYTES);
    if (sTitles && x >= 24 && x <= 36 && y >= 18 && y <= 23
        && ((cell + x * 3) % 7 < (sTitles > 9 ? 5 : 2)))
        top = (7 << 12) | (CONFETTI + (cell % 4) * 4);
    for (i = 0; i < 4; i++)
    {
        tiles[i] = (palette << 12) | ((slot + 1) * 4 + i);
        tiles[i+4] = top ? top + i : 0;
        palette >>= 4;
    }
    return TRUE;
}

// Update at most fifteen animated cells and one confetti strip in VBlank.
// This stays below the native queue's limit of twenty DMA requests.
void EbtAnimateCoast(void (*queue)(const u16 *, u16 *, u16))
{
    unsigned i;
    u16 tick = sTick++;
    for (i = tick & 15; i < CELLS; i += 16)
        if (sIndex[i] & ANIMATED)
            queue(Graphic(sIndex[i], tick), OFFSET(i), CELL_BYTES);
    if (sTitles && !(tick & 7))
        queue((const u16 *)(sConfetti + ((tick >> 3) & 7) * CELL_BYTES), OFFSET(CELLS), 4 * CELL_BYTES);
}

void EbtCoastMusic(void)
{
    const struct Coords16 *p = &gSaveBlock1Ptr->pos;
    bool8 nearby;
    if (!EbtOnCoast() || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_EBT_ISLAND))
        return;
    nearby = p->x >= 12 && p->x <= 31 && p->y >= 32 && p->y <= 46;
    if (nearby != sConcert)
    {
        sConcert = nearby;
        PlayNewMapMusic(nearby ? MUS_SLATEPORT : EbtRoute() ? MUS_SOOTOPOLIS : MUS_B_FRONTIER);
    }
}
