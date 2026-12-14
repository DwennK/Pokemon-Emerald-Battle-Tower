#include "global.h"
#include "ebt_language.h"
#include "sprite.h"
#include "decompress.h"
#include "../data/ebt/badges.h"

bool8 EbtFrenchBattle(void)
{
    return EbtInBattle() && !EBT_LANGUAGE;
}

// All summary pages share character block 2. Update the lettering after
// the original tiles have reached VRAM, while the screen is still blank.
void EbtSummaryBadges(void)
{
    unsigned i;
    if (!EbtFrenchBattle())
        return;
    for (i = 0; i < ARRAY_COUNT(sFrPosition); i++)
    {
        const u8 *placement = sFrPosition[i];
        CpuCopy32(sFrTitles + 8 * placement[2],
                  (u8 *)BG_CHAR_ADDR(2) + TILE_SIZE_4BPP * placement[0],
                  TILE_SIZE_4BPP * placement[1]);
    }
}

// Rental summaries have the three battle pages only. The last five
// category icons on the original sheet belong to the contest page.
void EbtLoadBadgeSheet(const struct CompressedSpriteSheet *sheet, bool8 types)
{
    struct SpriteSheet labels;
    if (!EbtFrenchBattle())
    {
        LoadCompressedSpriteSheet(sheet);
        return;
    }
    labels.data = types ? sFrTypes : sFrPartyStates;
    labels.tag = sheet->tag;
    labels.size = types ? sizeof(sFrTypes) : sheet->size;
    LoadSpriteSheet(&labels);
}

void EbtPartyPV(u8 *tiles)
{
    if (EbtFrenchBattle() && tiles != NULL)
    {
        CpuCopy32(sFrPV + 16, tiles + 52 * TILE_SIZE_4BPP, 64);
        CpuCopy32(sFrPV + 32, tiles + 59 * TILE_SIZE_4BPP, 64);
    }
}

const u8 *EbtHealthBadge(u8 id, const u8 *fallback)
{
    if (!EbtFrenchBattle())
        return fallback;
    if (id == 1 || id == 2)
        return (const u8 *)(sFrPV + (id - 1) * 8);
    if (id >= 21 && id <= 35)
        return (const u8 *)(sFrBattleStates + (id - 21) * 8);
    if (id >= 71 && id <= 115)
        return (const u8 *)(sFrBattleStates + (15 + id - 71) * 8);
    return fallback;
}
