#include "global.h"
#include "ebt_settings.h"
#include "ebt_ui.h"
#include "ebt_event.h"
#include "ebt_archive.h"
#include "data.h"
#include "decompress.h"
#include "field_effect.h"
#include "bg.h"
#include "fonts.h"
#include "../data/ebt/tile_ink.h"
#include "constants/rgb.h"
#include "constants/characters.h"
#include "gpu_regs.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "scanline_effect.h"
#include "script.h"
#include "sprite.h"
#include "task.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"

static const u16 sPalette[] = {
    RGB(0,2,6), RGB(1,4,9), RGB(2,7,13), RGB(3,10,16),
    RGB(2,14,19), RGB(0,20,22), RGB(7,28,24), RGB(21,31,29),
    RGB(31,26,17), RGB(31,20,7), RGB(31,31,29), RGB(6,15,20),
    RGB(2,11,13), RGB(31,12,10), RGB(11,7,7), RGB(18,23,26)
};
// Palette slots used by the shell. Keep white, dark ink and warnings legible.
static const u16 sThemes[][7] = {
    {RGB(1,5,12),RGB(2,9,17),RGB(3,13,21),RGB(2,20,26),RGB(8,28,31),RGB(31,22,8),RGB(2,14,22)},
    {RGB(1,6,6),RGB(1,9,8),RGB(1,13,10),RGB(2,20,13),RGB(12,31,20),RGB(31,24,9),RGB(2,13,9)},
    {RGB(3,3,9),RGB(5,5,13),RGB(8,8,17),RGB(13,12,22),RGB(21,20,31),RGB(31,17,22),RGB(7,6,16)},
    {RGB(6,4,3),RGB(10,7,4),RGB(14,10,5),RGB(22,15,8),RGB(31,24,13),RGB(31,21,6),RGB(12,8,4)}
};

void EbtApplyTheme(u16 offset)
{
    static const u8 slots[] = {I_INK,I_DARK,I_ROW,I_CYAN,I_MINT,I_GOLD,I_BAY};
    u16 colors[16];
    u8 i;
    memcpy(colors,sPalette,sizeof(colors));
    if (PREF(THEME))
        for (i = 0; i < ARRAY_COUNT(slots); i++)
            colors[slots[i]] = sThemes[PREF(THEME)-1][i];
    LoadPalette(colors,offset,sizeof(colors));
}

static const struct BgTemplate sBgs[] = {
    {.bg = 0, .mapBaseIndex = 31, .priority = 1},
    {.bg = 1, .charBaseIndex = 2, .mapBaseIndex = 30, .paletteMode = 1, .priority = 2}
};
static const struct WindowTemplate sWindows[] = {{0, 0, 0, 30, 20, 0, 1}, DUMMY_WIN_TEMPLATE};

EWRAM_DATA struct EbtDesk gEbtDesk = {0};
EWRAM_DATA struct EbtRoster gEbtDrafts[EBT_RULES] = {0};
EWRAM_DATA static u16 sPicture = 0;
EWRAM_DATA static u8 sPeople[2] = {0};
EWRAM_DATA static u8 sPeopleCount = 0;
EWRAM_DATA static u8 sIcons[12] = {0};
EWRAM_DATA static u8 sCount = 0;
EWRAM_DATA static bool8 sDirty = FALSE;

static void CB2_Desk(void);

// Tile 0 is blank. The full-screen window starts at tile 1. The middle
// eleven tile rows leave the title, controls and team ribbon independent.
#define POSTER_WORDS (30 * 11 * 8)
#define POSTER_FRAMES 12
#define POSTER_START_TILE (1 + 2 * 30)

struct PosterFrame
{
    u32 offset;
    u16 count;
};

static const u32 sIntermissions[] = INCBIN_U32("data/ebt/stage/posters.bin");
static const struct PosterFrame sFilm[] =
{
    #include "../../data/ebt/stage/frames.h"
};
typedef char check_frames[ARRAY_COUNT(sFilm) == POSTER_NONE * POSTER_FRAMES ? 1 : -1];

static EWRAM_DATA u8 sPoster = POSTER_NONE;
static EWRAM_DATA u8 sArrival = 0;
static EWRAM_DATA u8 sFilmTick = 0;
static EWRAM_DATA u8 sGlint = 0;

void UiPoster(u8 poster)
{
    if (poster >= POSTER_NONE)
        return;
    CpuFastCopy(sIntermissions + poster * POSTER_WORDS,
                gWindows[0].tileData + 2 * 30 * TILE_SIZE_4BPP,
                POSTER_WORDS * sizeof(u32));
    sPoster = poster;
}

static void AnimatePoster(void)
{
    static const u8 slide[] = {34,28,22,17,13,9,6,4,2,1,0};
    static const u16 focus[] =
    {
        RGB(31,20,7), RGB(31,21,8), RGB(31,22,9), RGB(31,23,9),
        RGB(31,24,10), RGB(31,23,9), RGB(31,22,9), RGB(31,21,8)
    };
    if (!gPaletteFade.active)
    {
        if (UI.scene == ST_MAP)
            UiMapPulse();
        if (!PREF(THEME) && UI.scene != ST_SETTINGS)
            gPlttBufferFaded[I_GOLD] = focus[(sGlint++ >> 3) & 7];
        if (sPoster == POSTER_VS && sPeopleCount == 2 && sArrival < ARRAY_COUNT(slide))
        {
            u8 x = slide[sArrival++];
            gSprites[sPeople[0]].x2 = -x;
            gSprites[sPeople[1]].x2 = x;
        }
    }
}

// No extra windows, palettes or sound timers. Only tile differences in
// regions without text are copied. A complete redraw always wins the frame.
static void PosterVBlank(void)
{
    const struct PosterFrame *slice;
    const u32 *pixels;
    unsigned count;
    if (sDirty || sPoster < POSTER_VS || sPoster >= POSTER_NONE || gPaletteFade.active)
        return;
    if (++sFilmTick >= 5 * POSTER_FRAMES)
        sFilmTick = 0;
    if (sFilmTick % 5 != 0)
        return;
    slice = sFilm + sPoster * POSTER_FRAMES + sFilmTick / 5;
    count = slice->count;
    pixels = sIntermissions + slice->offset;
    while (count--)
    {
        u32 tile = *pixels++;
        CpuFastCopy(pixels, (void *)(BG_CHAR_ADDR(0) + tile * TILE_SIZE_4BPP), TILE_SIZE_4BPP);
        pixels += 8;
    }
}


void EbtResetDrafts(void)
{
    memset(&UI, 0, sizeof(UI));
    memset(gEbtDrafts, 0, sizeof(gEbtDrafts));
    UI.rule = EBT_LOW;
    UI.number = 1;
    UI.target = EBT_ROSTER;
}

// Each aligned word is one 8-pixel tile row. Clip the two partial edge
// tiles and fill interior tile rows directly instead of touching every pixel.
void UiBox(u8 x, u8 y, u8 w, u8 h, u8 color)
{
    u32 fill = (color & 15) * 0x11111111u;
    u32 *base = (u32 *)gWindows[0].tileData;
    unsigned right = min(x + w, 240);
    unsigned bottom = min(y + h, 160);
    unsigned row;
    if (right <= x || bottom <= y)
        return;
    for (row = y; row < bottom; row++)
    {
        u32 *dst = base + (row >> 3) * 240 + (row & 7) + (x & ~7);
        unsigned left = x;
        if (x & 7)
        {
            unsigned next = (x | 7) + 1;
            u32 mask = 0xFFFFFFFFu << ((x & 7) * 4);
            if (next > right)
                mask &= 0xFFFFFFFFu >> ((next - right) * 4);
            *dst = (*dst & ~mask) | (fill & mask);
            dst += 8;
            left = next;
        }
        while (left + 8 <= right)
        {
            *dst = fill;
            dst += 8;
            left += 8;
        }
        if (left < right)
        {
            u32 mask = 0xFFFFFFFFu >> ((left + 8 - right) * 4);
            *dst = (*dst & ~mask) | (fill & mask);
        }
    }
}

// Only simple Latin text in these panels. The native dialogue printer still
// handles battle scripts and control codes. Split each glyph across at most
// two 4bpp tiles, preserving the pixels behind transparent glyph areas.
static void LabelText(u8 x, u8 y, u8 font, u8 color, const u8 *str)
{
    const u32 *ink = sInk[color];
    const u16 *glyph = font == FONT_SMALL ? gFontSmallLatinGlyphs : gFontSmallNarrowLatinGlyphs;
    const u8 *width = font == FONT_SMALL ? gFontSmallLatinGlyphWidths : gFontSmallNarrowLatinGlyphWidths;
    u32 *base = (u32 *)gWindows[0].tileData;
    unsigned right = x;
    bool8 word = TRUE;
    while (*str != EOS)
    {
        u8 ch = *str++;
        unsigned shift = (right & 7) * 4;
        unsigned row;
        const u16 *src = glyph + ch * 32;
        u32 *dst = base + (y >> 3) * 240 + (y & 7) + (right & ~7);
        if (right + width[ch] > 240)
            break;
        if (y == 145 && word && ch)
        {
            const u8 *next = str - 1;
            while ((*next >= CHAR_A && *next <= CHAR_Z) || *next == CHAR_SLASH)
                next++;
            ink = sInk[(*next == CHAR_SPACE || *next == EOS) ? I_SAND : color];
        }
        word = ch == CHAR_SPACE;
        if (ch)
        {
            for (row = 0; row < 13 && row + y < 160; row++)
            {
                u16 bits;
                if (row == 8)
                    src += 8;
                bits = *src++;
                if (bits)
                {
                    u32 lo = ink[bits >> 8];
                    u32 hi = ink[bits & 255];
                    u32 mask = (lo >> 16) | (hi & 0xFFFF0000);
                    u32 pixels = (lo & 0xFFFF) | (hi << 16);
                    *dst = (*dst & ~(mask << shift)) | (pixels << shift);
                    if (shift && right < 232)
                        dst[8] = (dst[8] & ~(mask >> (32 - shift))) | (pixels >> (32 - shift));
                }
                dst++;
                if (((row + y) & 7) == 7)
                    dst += 232;
            }
        }
        right += width[ch];
    }
}

static void Text(u8 x, u8 y, u8 font, u8 color, const u8 *str)
{
    u8 inks[3] = {0, 0, 0};
    if (font == FONT_SMALL || font == FONT_SMALL_NARROW)
    {
        LabelText(x, y, font, color, str);
        return;
    }
    inks[1] = color;
    inks[2] = color == I_INK ? I_SAND : I_INK;
    AddTextPrinterParameterized3(0, font, x, y, inks, TEXT_SKIP_DRAW, str);
}

void UiPrint(u8 x, u8 y, u8 color, const u8 *str)
{
    Text(x, y, FONT_SMALL, color, str);
}

void UiBold(u8 x, u8 y, u8 color, const u8 *str)
{
    Text(x, y, FONT_NORMAL, color, str);
}

void UiRight(u8 x, u8 y, u8 color, const u8 *str)
{
    s16 start = x - GetStringWidth(FONT_SMALL, str, 0);
    UiPrint(start < 0 ? 0 : start, y, color, str);
}

void UiCenter(u8 x, u8 y, u8 color, const u8 *str)
{
    s16 start = x - GetStringWidth(FONT_SMALL, str, 0) / 2;
    UiPrint(start < 0 ? 0 : start, y, color, str);
}

void UiFit(u8 x, u8 y, u8 w, u8 color, const u8 *str)
{
    u8 font = GetStringWidth(FONT_SMALL, str, 0) > w ? FONT_SMALL_NARROW : FONT_SMALL;
    Text(x, y, font, color, str);
}

void UiNumber(u8 x, u8 y, u8 color, u32 number)
{
    u8 buffer[12];
    ConvertIntToDecimalStringN(buffer, number, STR_CONV_MODE_LEFT_ALIGN, number < 1000 ? 3 : 9);
    UiRight(x, y, color, buffer);
}

void UiRatio(u8 x, u8 y, u8 color, u16 left, u16 right)
{
    u8 buffer[14];
    u8 *end = ConvertIntToDecimalStringN(buffer, left, STR_CONV_MODE_LEFT_ALIGN, 5);
    end = StringCopy(end, L(DIVIDER));
    ConvertIntToDecimalStringN(end, right, STR_CONV_MODE_LEFT_ALIGN, 5);
    UiRight(x, y, color, buffer);
}

void UiFooter(const u8 *hint)
{
    UiBox(0, 144, 240, 16, I_INK);
    UiBox(0, 144, 240, 1, I_BLUE);
    if (hint && (PREF(HINT) || UI.scene == ST_SETTINGS || UI.scene == ST_WRITE))
        UiCenter(120, 145, I_ICE, hint);
}

void UiBegin(const u8 *title, const u8 *right, const u8 *hint)
{
    u8 i;
    FillWindowPixelBuffer(0, PIXEL_FILL(I_DARK));
    UiFooter(hint);
    UiBox(0, 0, 240, 16, I_BAY);
    UiBox(0, 16, 240, 1, I_TEAL);
    for (i = 0; i < 13; i++)
    {
        UiBox(7 - i / 2, i + 2, 4, 1, I_MINT);
        UiBox(13 - i / 2, i + 2, 2, 1, I_GOLD);
    }
    if (right && GetStringWidth(FONT_NORMAL,title,0) + GetStringWidth(FONT_SMALL,right,0) > 210)
        UiFit(19,1,210 - GetStringWidth(FONT_SMALL,right,0),I_WHITE,title);
    else
        UiBold(19, 0, I_WHITE, title);
    if (right)
        UiRight(235, 1, I_MINT, right);
}

void UiCard(u8 x, u8 y, u8 w, u8 h, u8 color)
{
    UiBox(x + 2, y + h, w - 4, 1, I_INK);
    UiBox(x + 2, y, w - 4, 1, color);
    UiBox(x + 1, y + 1, w - 2, 1, color);
    UiBox(x, y + 2, w, h - 4, color);
    UiBox(x + 1, y + h - 2, w - 2, 1, color);
    UiBox(x + 2, y + h - 1, w - 4, 1, color);
    if (color == I_GOLD && w >= 8)
    {
        UiBox(x + 2, y, w - 4, 1, I_SAND);
        UiBox(x + 2, y + h - 1, w - 4, 1, I_SHADE);
    }
}

void UiOption(u8 x, u8 y, u8 w, bool8 active, const u8 *str)
{
    UiCard(x, y, w, 15, active ? I_GOLD : I_ROW);
    if (active)
    {
        UiBox(x + 2, y + 1, w - 4, 1, I_SAND);
        UiPrint(x + 4, y, I_INK, L(INDICATOR));
    }
    UiFit(x + 14, y, w - 17, active ? I_INK : I_WHITE, str);
}

void UiTrainer(u8 facilityClass, u8 x, u8 y)
{
    u8 id;
    if (sPeopleCount == 2)
        return;
    id = CreateTrainerSprite(gFacilityClassToPicIndex[facilityClass], x, y, 0,
               &gDecompressionBuffer[sPeopleCount * TRAINER_PIC_SIZE]);
    if (id < MAX_SPRITES)
    {
        sPeople[sPeopleCount++] = id;
        gSprites[id].oam.priority = 0;
    }
}

void UiMon(u16 species, u32 pid, u8 x, u8 y)
{
    sPicture = CreateMonPicSprite_HandleDeoxys(species, EBT_OT, pid, TRUE, x, y, 15, TAG_NONE);
    if (sPicture < MAX_SPRITES)
        gSprites[sPicture].oam.priority = 0;
}

void UiIcon(const struct EbtSet *set, u8 x, u8 y, bool8 selected)
{
    u8 id;
    if (!set || sCount == ARRAY_COUNT(sIcons))
        return;
    id = CreateMonIcon(set->speciesId, SpriteCB_MonIcon, x, y, 1, set->personality, TRUE);
    if (id < MAX_SPRITES)
    {
        sIcons[sCount++] = id;
        gSprites[id].oam.priority = 0;
        StartSpriteAnim(&gSprites[id], selected ? 1 : 0);
    }
}

void UiTypes(u16 species, u8 x, u8 y, u8 width, u8 color)
{
    u8 a = gSpeciesInfo[species].types[0], b = gSpeciesInfo[species].types[1];
    u8 name[25];
    u8 *end = StringCopy(name, EbtType(a));
    if (a != b)
        StringCopy(StringCopy(end, L(DIVIDER)), EbtType(b));
    UiFit(x, y, width, color, name);
}

void UiRibbon(u8 pos)
{
    u8 i;
    for (i = 0; i < EBT_ROSTER; i++)
    {
        const struct EbtSet *s = MEMBER(i);
        u8 x = i * 40 + 1;
        UiCard(x, 110, 38, 32, pos == i ? I_GOLD : s ? I_CYAN : I_ROW);
        if (s)
        {
            UiIcon(s, x + 19, 124, pos == i);
            if (SLOT(i).itemId)
            {
                UiBox(x + 30, 135, 5, 5, I_INK);
                UiBox(x + 31, 136, 3, 3, I_SAND);
            }
        }
        else
            UiNumber(x + 21, 118, pos == i ? I_INK : I_GRAY, i + 1);
    }
}

u8 UiNext(u8 pos, s16 delta, u8 count)
{
    s16 next = pos + delta;
    if (next < 0)
        return count - 1;
    return next >= count ? 0 : next;
}

s8 UiVertical(void)
{
    if (JOY_REPEAT(DPAD_UP))
        return -1;
    if (JOY_REPEAT(DPAD_DOWN))
        return 1;
    return 0;
}

s8 UiHorizontal(void)
{
    if (JOY_REPEAT(DPAD_LEFT))
        return -1;
    if (JOY_REPEAT(DPAD_RIGHT))
        return 1;
    return 0;
}

s8 UiShoulders(void)
{
    if (JOY_REPEAT(L_BUTTON))
        return -1;
    if (JOY_REPEAT(R_BUTTON))
        return 1;
    return 0;
}

void UiBeep(void)
{
    PlaySE(SE_SELECT);
}

void UiRedraw(void)
{
    sDirty = TRUE;
}

void UiScene(u8 scene)
{
    UI.scene = scene;
    UI.held = 0;
    UiRedraw();
}

void UiNote(u16 text, u8 back)
{
    UI.notice = text;
    UI.back = back;
    UiScene(ST_NOTE);
}

void UiAsk(u16 text, u8 back)
{
    UI.notice = text;
    UI.back = back;
    UI.question = 1;
    UiScene(ST_CONFIRM);
}

void UiError(u8 check)
{
    static const u16 errors[] = {ET_READY, ET_NEED_SIX, ET_RESTRICT_REASON, ET_ALREADY,
                                 ET_BAD_ITEM, ET_USED_ITEM, ET_NO_TRIO, ET_BAD_SLOT};
    PlaySE(SE_FAILURE);
    UiNote(errors[check], UI.scene);
}

static void ClearArt(void)
{
    if (sPicture < MAX_SPRITES)
        FreeAndDestroyMonPicSprite(sPicture);
    sPicture = 0xFFFF;
    while (sPeopleCount)
        DestroySpriteAndFreeResources(&gSprites[sPeople[--sPeopleCount]]);
    while (sCount)
        FreeAndDestroyMonIconSprite(&gSprites[sIcons[--sCount]]);
}

static void Draw(void)
{
    sDirty = TRUE;
    sPoster = POSTER_NONE;
    sArrival = sFilmTick = 0;
    ClearArt();
    if (UI.scene == ST_MAP)
        UiMapDraw();
    else if (UI.scene == ST_SETTINGS)
        EbtSettingsDraw();
    else if (UI.scene == ST_PROFILE)
        EbtDrawProfile();
    else if (UI.scene == ST_NOTE || UI.scene == ST_CONFIRM)
    {
        UiBegin(EbtRuleName(UI.rule), NULL, UI.scene == ST_NOTE ? L(NEXT_HINT) : L(MENU_HINT));
        UiCard(5, 31, 230, 72, I_ROW);
        UiCenter(120, 46, I_SAND, EbtText(UI.notice));
        if (UI.scene == ST_CONFIRM)
        {
            UiOption(38, 73, 78, !UI.question, L(YES));
            UiOption(124, 73, 78, UI.question, L(NO));
        }
        UiRibbon(UI.slot);
    }
    else if (UI.scene == ST_WRITE || UI.scene == ST_SUSPENDED)
    {
        UiBegin(L(FILE_TITLE), gSaveBlock2Ptr->playerName, UI.scene == ST_WRITE ? L(WAIT_SAVE) : L(TITLE_BACK));
        UiCard(5, 37, 230, 57, I_ROW);
        UiCenter(120, 57, I_MINT, UI.scene == ST_WRITE ? L(WRITING) : L(SAVE_DONE));
        UiRibbon(EBT_ROSTER);
    }
    else if (UI.scene >= ST_MODELS && UI.scene <= ST_MODEL_NAME)
        UiModelDraw();
    else if (UI.scene >= ST_CUP)
        UiEventDraw();
    else
        UiRentalDraw();
    CopyWindowToVram(0, COPYWIN_FULL);
    sDirty = FALSE;
}

static void VBlank(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    PosterVBlank();
}

static void InitDesk(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    ResetTasks();
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetAllPicSprites();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgs, ARRAY_COUNT(sBgs));
    UiMapReset();
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    InitWindows(sWindows);
    DeactivateAllTextPrinters();
    PutWindowTilemap(0);
    EbtApplyTheme(0);
    LoadMonIconPalettes();
    sPicture = 0xFFFF;
    sCount = sPeopleCount = 0;
    UI.exit = 0;
    Draw();
    AnimateSprites();
    AnimatePoster();
    BuildOamBuffer();
    BeginNormalPaletteFade(PALETTES_ALL, EbtFadeDelay(), 16, 0, RGB_BLACK);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlank);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    if (UI.scene == ST_MAP)
        ShowBg(1);
    SetMainCallback2(CB2_Desk);
}

void UiResume(u8 scene)
{
    UI.scene = scene;
    UI.held = 0;
    InitDesk();
}

void UiBattle(void)
{
    UI.exit = 2;
    BeginNormalPaletteFade(PALETTES_ALL, PREF(INTRO) ? -8 : 2 - 2 * EbtSpeed(), 0, 16, RGB_BLACK);
}

static void CB2_EnterDesk(void)
{
    if (!UpdatePaletteFade())
    {
        CleanupOverworldWindowsAndTilemaps();
        InitDesk();
    }
}

void UiOpen(u8 scene)
{
    // The map already owns the desk. Reuse the same gate initializers
    // without freeing the overworld or allocating a second window.
    if (UI.fromMap)
    {
        UiScene(scene);
        return;
    }
    UI.scene = scene;
    UI.held = 0;
    SetMainCallback1(NULL);
    BeginNormalPaletteFade(PALETTES_ALL, EbtFadeDelay(), 0, 16, RGB_BLACK);
    SetMainCallback2(CB2_EnterDesk);
}

void UiExit(void)
{
    if (UI.fromMap)
    {
        UI.fromMap = FALSE;
        UiScene(ST_MAP);
        return;
    }
    UI.exit = 1;
    BeginNormalPaletteFade(PALETTES_ALL, EbtFadeDelay(), 0, 16, RGB_BLACK);
}

void UiSave(u8 back)
{
    UiAsk(EbtOverwritesProfile() ? ET_OVERWRITE_PROFILE : back == ST_BRIEF ? ET_SUSPEND : ET_SAVE_NOW, back);
}

static void WriteSave(void)
{
    if (++UI.held < 3)
        return;
    if (UI.back == ST_BRIEF)
        EbtPause();
    if ((UI.back == ST_BRIEF && !EbtSuspended()) || !EbtSaveProfile())
    {
        EbtUnpause();
        UiNote(ET_SAVE_FAIL, UI.back);
        return;
    }
    PlaySE(SE_SAVE);
    if (UI.back == ST_BRIEF)
        UiScene(ST_SUSPENDED);
    else
        UiNote(ET_SAVE_DONE, UI.back);
}

static void CB2_Desk(void)
{
    if (!gPaletteFade.active && !IsDma3ManagerBusyWithBgCopy())
    {
        if (UI.exit)
        {
            SetVBlankCallback(NULL);
            ClearArt();
            FreeMonIconPalettes();
            FreeAllWindowBuffers();
            if (UI.exit == 2)
            {
                EbtLaunchBattle();
                return;
            }
            SetMainCallback1(CB1_Overworld);
            SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
            return;
        }
        if (UI.scene == ST_MAP)
            UiMapInput();
        else if (UI.scene == ST_SETTINGS)
        {
            if (EbtSettingsKey() && EbtSettingsInput())
                UiRedraw();
            if (!UI.exit && UI.scene == ST_SETTINGS)
                EbtSettingsTick();
        }
        else if (UI.scene == ST_PROFILE)
        {
            if (KEY(B_BUTTON | A_BUTTON | START_BUTTON))
                UiExit();
        }
        else if (UI.scene == ST_BRIEF && KEY(SELECT_BUTTON))
            EbtShowSettings(SETTINGS_BREAK);
        else if (UI.scene == ST_NOTE)
        {
            if (KEY(A_BUTTON | B_BUTTON))
                UiScene(UI.back);
        }
        else if (UI.scene == ST_CONFIRM && (UiHorizontal() || UiVertical()))
        {
            UI.question ^= 1;
            UiRedraw();
        }
        else if (UI.scene == ST_CONFIRM && (KEY(B_BUTTON) || (KEY(A_BUTTON) && UI.question)))
            UiScene(UI.back);
        else if (UI.scene == ST_CONFIRM && (UI.notice == ET_OVERWRITE_PROFILE
              || UI.notice == ET_SUSPEND || UI.notice == ET_SAVE_NOW))
        {
            if (KEY(A_BUTTON))
                UiScene(ST_WRITE);
        }
        else if (UI.scene == ST_WRITE)
            WriteSave();
        else if (UI.scene == ST_SUSPENDED)
        {
            if (KEY(A_BUTTON | B_BUTTON | START_BUTTON))
                DoSoftReset();
        }
        else if ((UI.scene >= ST_MODELS && UI.scene <= ST_MODEL_NAME)
              || (UI.scene == ST_CONFIRM && UI.back >= ST_MODELS && UI.back <= ST_MODEL_NAME))
            UiModelInput();
        else if (UI.scene >= ST_CUP || (UI.scene == ST_CONFIRM && UI.back >= ST_CUP))
            UiEventInput();
        else
            UiRentalInput();
        if (sDirty)
        {
            if (UI.scene != ST_SETTINGS)
                UiBeep();
            Draw();
        }
    }
    AnimateSprites();
    AnimatePoster();
    BuildOamBuffer();
    UpdatePaletteFade();
}
