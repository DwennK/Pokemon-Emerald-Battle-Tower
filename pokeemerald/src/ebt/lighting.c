#include "global.h"
#include "ebt.h"
#include "constants/rgb.h"
#include "palette.h"

// Apply at tileset load, before weather fades. Objects, windows and all
// interior palettes stay independent of the exterior's local lighting.
void EbtIslandLight(u16 offset, u16 count)
{
    u16 i;
    const struct WarpData *loc = &gSaveBlock1Ptr->location;
    if (loc->mapGroup != MAP_GROUP(MAP_EBT_ISLAND)
      || (loc->mapNum != MAP_NUM(MAP_EBT_ISLAND) && loc->mapNum != MAP_NUM(MAP_EBT_EAST))
      || !EbtRoute())
        return;
    for (i = offset; i < offset+count; i++)
    {
        u16 c = gPlttBufferUnfaded[i];
        u8 r = GET_R(c), g = GET_G(c), b = GET_B(c);
        if (i >= 96 && r >= 26 && g >= 16 && b < 15)
            c = RGB(31,24,10);
        else if (i >= 96 && b > 24 && g > 20 && r < 18)
            c = RGB(12,26,31);
        else if (r > 25 && g < 16)
            c = RGB(24,7,12);
        else
            c = RGB(1 + r*3/8, 2 + g*13/32, 5 + b*9/16 + g/8);
        gPlttBufferUnfaded[i] = gPlttBufferFaded[i] = c;
    }
}
