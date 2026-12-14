#include "global.h"
#include "ebt_event.h"
#include "palette.h"

// BG3 has 512 character tiles. The native terrain uses IDs 0..98, leaving
// 128..511 for the distant spectators and skyline. Keep BG0..2, the
// platforms and all text, health boxes and sprite resources untouched.
#define SCENES 12
#define FRAMES 8
#define ROWS 4
#define FRAME_BYTES (ROWS * 32 * sizeof(u16))
#define START_TILE 128
#define START_MAP ((u16 *)BG_SCREEN_ADDR(26))
#define START_GFX ((void *)(BG_CHAR_ADDR(2) + START_TILE * TILE_SIZE_4BPP))

struct Backdrop
{
    u32 offset;
    u16 count;
};

static const struct Backdrop sScenes[] =
{
    #include "../../data/ebt/arena/scenes.h"
};
static const u32 sViews[] = INCBIN_U32("data/ebt/arena/backgrounds.bin");
typedef char check_scene_count[ARRAY_COUNT(sScenes) == 2 * SCENES ? 1 : -1];

static EWRAM_DATA const u32 *sArenaFrames = NULL;
static EWRAM_DATA u8 sArenaPhase = 0;
static EWRAM_DATA u8 sArenaDelay = 0;

void EbtLoadArena(void)
{
    const struct Backdrop *desc;
    const u32 *colors, *frames;
    u8 scene;

    sArenaFrames = NULL;
    if (!EbtInBattle())
        return;
    scene = SERIES.arena;
    if (RUN.mode == EBT_CHAMPIONS && RUN.division >= 8)
        scene = RUN.division == 9 ? 11 : 10;
    if (scene >= SCENES)
        return;
    desc = &sScenes[scene + (RUN.route ? SCENES : 0)];
    colors = sViews + desc->offset;
    frames = colors + PLTT_SIZE_4BPP / sizeof(u32);
    LoadPalette(colors, BG_PLTT_ID(4), PLTT_SIZE_4BPP);
    CpuFastCopy(frames + FRAMES * FRAME_BYTES / sizeof(u32), START_GFX, desc->count * TILE_SIZE_4BPP);
    CpuFastCopy(frames, START_MAP, FRAME_BYTES);
    sArenaPhase = 0;
    sArenaDelay = 0;
    sArenaFrames = frames;
}

void EbtAnimateArena(void)
{
    // Special attacks can temporarily replace all of BG3. Only update our own
    // map. DrawMainBattleBackground reinstalls it when the attack finishes.
    if (sArenaFrames && ++sArenaDelay == 12)
    {
        const u32 *frame = sArenaFrames + sArenaPhase * (FRAME_BYTES / sizeof(u32));
        sArenaDelay = 0;
        if (*(volatile u32 *)START_MAP != frame[0])
        {
            sArenaFrames = NULL;
            return;
        }
        sArenaPhase = (sArenaPhase + 1) & (FRAMES - 1);
        CpuFastCopy(sArenaFrames + sArenaPhase * (FRAME_BYTES / sizeof(u32)), START_MAP, FRAME_BYTES);
    }
}
