#include "global.h"
#include "ebt_ui.h"
#include "ebt_coast.h"
#include "ebt_settings.h"
#include "ebt_event.h"
#include "bg.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/trainers.h"
#include "data.h"
#include "decompress.h"
#include "field_effect.h"
#include "fieldmap.h"
#include "gpu_regs.h"
#include "load_save.h"
#include "m4a.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "new_game.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "save.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"

enum { INTRO, TITLE, LANGUAGE, PROFILE, AVATAR, KEYBOARD, CONFIRM, BLOCKED, FADE, SETTINGS };
enum { NEW_PROFILE, CONTINUE_GAME, CHOOSE_AVATAR, PLAYER_NAME, SAIL, BACK, CHANGE,
       MENU_SETTINGS, MENU_PROFILE, MENU_RECORDS, MENU_SAVE, MENU_TITLE, MENU_ROUTE, MENU_CLOSE,
       SAVE_CONFIRM, SAVE_OK, SAVE_ERROR, TITLE_CONFIRM, NO_SAVE, ERASE_WARNING,
       CHANGE_CASE, PRESS_START, NO_FLASH, NO_NAME, FULL_NAME, ENABLED, DISABLED, BACKUP_LOADED, BACK_TO_RUN };

static const u8 sLabels[][2][40] =
{
    [NEW_PROFILE]  = {_("Nouvelle partie"), _("New game")},
    [CONTINUE_GAME]= {_("Continuer"), _("Continue")},
    [CHOOSE_AVATAR]= {_("Choisis ton personnage"), _("Choose your character")},
    [PLAYER_NAME]  = {_("Ton nom"), _("Your name")},
    [SAIL]         = {_("Cap sur l'île !"), _("Sail to the island!")},
    [BACK]         = {_("B  Retour"), _("B  Back")},
    [CHANGE]       = {_("A  Choisir"), _("A  Select")},
    [MENU_SETTINGS]= {_("Paramètres"), _("Settings")},
    [MENU_PROFILE] = {_("Profil"), _("Profile")},
    [MENU_RECORDS] = {_("Records"), _("Records")},
    [MENU_SAVE]    = {_("Sauvegarder"), _("Save")},
    [MENU_TITLE]   = {_("Écran titre"), _("Title screen")},
    [MENU_ROUTE]   = {_("Parcours"), _("Route")},
    [MENU_CLOSE]   = {_("Fermer"), _("Close")},
    [SAVE_CONFIRM] = {_("Sauvegarder ici ?"), _("Save here?")},
    [SAVE_OK]      = {_("Partie sauvegardée !"), _("Game saved!")},
    [SAVE_ERROR]   = {_("Échec de sauvegarde."), _("Save failed.")},
    [TITLE_CONFIRM]= {_("Quitter sans sauver ?"), _("Quit without saving?")},
    [NO_SAVE]      = {_("Sauvegarde protégée"), _("Protected save")},
    [ERASE_WARNING]= {_("Sauver écrase le profil."), _("Save over old profile?")},
    [CHANGE_CASE]  = {_("SELECT  Casse"), _("SELECT  Case")},
    [PRESS_START]  = {_("START  OK"), _("START  OK")},
    [NO_FLASH]     = {_("Flash indisponible"), _("Flash unavailable")},
    [NO_NAME]      = {_("Saisis un nom"), _("Enter a name")},
    [FULL_NAME]    = {_("7 lettres max."), _("7 letters max.")},
    [ENABLED]      = {_("Oui"), _("On")},
    [DISABLED]     = {_("Non"), _("Off")},
    [BACKUP_LOADED]= {_("Copie de secours chargée"), _("Backup loaded")},
    [BACK_TO_RUN]  = {_("Reprendre la série"), _("Resume run")},
};

static const u8 sLanguages[2][12] = {_("Français"), _("English")};
static const u8 sKeys[2][41] = {
    _("ABCDEFGHIJKLMNOPQRSTUVWXYZÉÈÀÇ0123456789"),
    _("abcdefghijklmnopqrstuvwxyzéèàç0123456789")
};
static const u32 sTitle[] = INCBIN_U32("graphics/ebt/title.bin");
static const u32 sMoonTitle[] = INCBIN_U32("graphics/ebt/moon.bin");
static const u16 sMoonColors[] =
{
    RGB(1,2,5), RGB(1,2,5), RGB(2,3,9), RGB(4,5,14),
    RGB(6,7,18), RGB(8,10,23), RGB(11,14,27), RGB(18,25,31),
    RGB(27,17,17), RGB(31,24,12), RGB(29,31,31), RGB(11,8,20),
    RGB(4,5,13), RGB(29,9,15), RGB(22,16,15), RGB(11,16,25)
};
static const u8 sRoutes[2][2][9] = {{_("Soleil"),_("Sun")},{_("Lune"),_("Moon")}};
static const u16 sColors[] =
{
    RGB(1,3,7), RGB(1,4,9), RGB(2,7,14), RGB(2,11,18),
    RGB(1,16,21), RGB(1,21,23), RGB(6,26,24), RGB(18,30,26),
    RGB(31,26,16), RGB(31,19,6), RGB(31,31,28), RGB(5,12,16),
    RGB(2,13,14), RGB(30,7,7), RGB(28,16,9), RGB(16,22,25)
};
static const struct BgTemplate sBg = {.bg = 0, .mapBaseIndex = 31, .priority = 1};
static const struct WindowTemplate sWindows[] = {{0, 0, 0, 30, 20, 0, 1}, DUMMY_WIN_TEMPLATE};
static const struct WindowTemplate sPanel = {0, 9, 1, 20, 18, 15, 1};

struct IslandUI
{
    u8 page, lang, choice, gender, key, lower, count, error;
    u8 sprites[2], name[PLAYER_NAME_LENGTH + 1];
    u8 ticks, resume, saved;
};

EWRAM_DATA static struct IslandUI sUI = {0};
static void CB2_EbtMenu(void);
static void Task_EbtPanel(u8 taskId);

void EbtSetLanguage(u8 language)
{
    EBT_LANGUAGE = sUI.lang = PREF(LANG) = language;
}

u16 EbtLanguage(void)
{
    return EBT_LANGUAGE;
}

static const u8 *Label(u8 id)
{
    return sLabels[id][sUI.lang];
}

// The title, keyboard and desk all use window 0 at 30 x 20 tiles.
// The packed 4bpp fill writes eight pixels at once on aligned tile rows.
static void Center(u8 x, u8 y, u8 color, const u8 *str)
{
    UiBold(x - GetStringWidth(FONT_NORMAL, str, 0) / 2, y, color, str);
}

static void Option(u8 i, u8 y, const u8 *str)
{
    bool8 on = i == sUI.choice;
    UiBox(41, y+2, 158, 23, 1);
    UiBox(41, y, 158, 22, on ? 9 : 4);
    UiBox(43, y+1, 154, 19, on ? 10 : 2);
    if (on)
        UiBox(41, y, 5, 22, 9);
    Center(120, y+2, on ? 1 : 7, str);
}

static const u8 sDeleteEn[] = _("B  Delete");
static const u8 sDeleteFr[] = _("B  Effacer");
static const u8 sMark[] = _("E   B   T");
static const u8 sIsland[] = _("BATTLE ISLAND");
static const u8 sTower[] = _("BATTLE TOWER");
static const u8 sStart[] = _("START");
static const u8 sShortcut[][30] = {_("SELECT  Paramètres"), _("SELECT  Settings")};
static const u8 sLanguage[] = _("LANGUE   /   LANGUAGE");
static const u8 sBrand[] = _("EMERALD BATTLE TOWER");
static const u8 sDamageEn[] = _("Unknown or damaged data.");
static const u8 sDamageFr[] = _("Données inconnues ou abîmées.");
static const u8 sSafeEn[] = _("No data was written.");
static const u8 sSafeFr[] = _("Aucune donnée écrite.");
static const u8 sSwitch[] = _("SELECT  FR / EN");
static const u8 sBadge[] = _("EBT");
static const u8 sArrow[] = _(">");
static const u8 sOk[] = _("A  OK");
static const u8 sWritingEn[] = _("Saving...");
static const u8 sWritingFr[] = _("Sauvegarde...");

static void DrawKeyboard(void)
{
    u8 i, x, y;
    u8 ch[2] = {0, EOS};
    UiBold(16, 6, 7, Label(PLAYER_NAME));
    if (sUI.error)
        UiBold(122, 6, 8, Label(sUI.error));
    else
        UiBold(112, 6, 10, sUI.name);
    UiBox(14, 25, 212, 1, 5);
    for (i = 0; i < 40; i++)
    {
        x = 16 + (i % 10)*21;
        y = 33 + (i / 10)*22;
        ch[0] = sKeys[sUI.lower][i];
        UiBox(x, y, 18, 19, i == sUI.key ? 9 : 3);
        Center(x+9, y+1, i == sUI.key ? 1 : 10, ch);
    }
    Center(120, 121, 7, Label(CHANGE_CASE));
    UiBold(14, 141, 10, sUI.count ? (sUI.lang ? sDeleteEn : sDeleteFr) : Label(BACK));
    UiBold(158, 141, 8, Label(PRESS_START));
}

static void DrawPage(void)
{
    u8 i;
    for (i = 0; i < 2; i++)
        gSprites[sUI.sprites[i]].invisible = sUI.page != AVATAR;
    LoadPalette(sUI.saved && EbtRoute() && sUI.page == TITLE ? sMoonColors : sColors, 0, sizeof(sColors));
    FillWindowPixelBuffer(0, PIXEL_FILL(2));
    for (i = 0; i < 10; i++)
    {
        UiBox(0, 118+i*2, 240, 2, i < 4 ? 3 : 4);
        UiBox((i*73)%211, 121+i*2, 21, 1, 5);
    }
    UiBox(0, 0, 240, 2, 6);
    UiBox(0, 139, 240, 21, 1);
    if (sUI.page >= LANGUAGE && sUI.page <= CONFIRM && sUI.page != KEYBOARD)
    {
        UiBold(14, 141, 7, Label(BACK));
        UiBold(158, 141, 8, Label(CHANGE));
    }
    switch (sUI.page)
    {
    case INTRO:
        UiBox(82, 81, 76, 2, 6);
        Center(120, 56, 10, sMark);
        Center(120, 90, 8, sIsland);
        break;
    case TITLE:
        CpuCopy32(sUI.saved && EbtRoute() ? sMoonTitle : sTitle, (void *)GetWindowAttribute(0, WINDOW_TILE_DATA), sizeof(sTitle));
        Center(120, 39, 10, sTower);
        Center(120, 122, 10, sStart);
        if (sUI.saved || gSaveFileStatus == SAVE_STATUS_EMPTY)
        {
            UiBox(62,142,116,16,1);
            UiCenter(120,142,7,sShortcut[sUI.lang]);
        }
        break;
    case LANGUAGE:
        Center(120, 16, 7, sLanguage);
        for (i = 0; i < 2; i++)
            Option(i, 54+i*30, sLanguages[i]);
        break;
    case PROFILE:
        Center(120, 14, 7, sBrand);
        UiBox(66, 32, 108, 1, 5);
        if (sUI.saved)
        {
            Center(120, 34, 10, gSaveBlock2Ptr->playerName);
            Option(0, 56, Label(EbtSuspended() ? BACK_TO_RUN : CONTINUE_GAME));
            if (!sUI.choice && EbtRecovered())
                Center(120, 114, 8, Label(BACKUP_LOADED));
        }
        Option(sUI.saved, sUI.saved ? 85 : 58, Label(NEW_PROFILE));
        if (!sUI.saved)
            Center(120, 93, 7, sLanguages[sUI.lang]);
        if (sUI.saved && sUI.choice)
            Center(120, 114, 8, Label(ERASE_WARNING));
        break;
    case AVATAR:
        Center(120, 12, 10, Label(CHOOSE_AVATAR));
        for (i = 0; i < 2; i++)
        {
            UiBox(23+i*104, 39, 90, 87, sUI.gender == i ? 9 : 4);
            UiBox(25+i*104, 41, 86, 83, sUI.gender == i ? 7 : 3);
            UiBox(44+i*104, 113, 48, 3, sUI.gender == i ? 9 : 4);
        }
        break;
    case KEYBOARD:
        UiBox(0, 118, 240, 21, 2);
        DrawKeyboard();
        break;
    case CONFIRM:
        Center(120, 20, 7, Label(PLAYER_NAME));
        Center(120, 44, 10, sUI.name);
        Option(0, 80, Label(SAIL));
        if (sUI.saved)
            Center(120, 112, 8, Label(ERASE_WARNING));
        break;
    case BLOCKED:
        Center(120, 22, 8, Label(gSaveFileStatus == SAVE_STATUS_NO_FLASH ? NO_FLASH : NO_SAVE));
        Center(120, 54, 10, sUI.lang ? sDamageEn : sDamageFr);
        Center(120, 76, 10, sUI.lang ? sSafeEn : sSafeFr);
        Center(120, 112, 7, sSwitch);
        Center(120, 141, 8, Label(BACK));
        break;
    }
    CopyWindowToVram(0, COPYWIN_FULL);
}

static void EbtVBlank(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_EbtBoot(void)
{
    u8 i, id;
    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    ResetTasks();
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetSpriteData();
    FreeAllSpritePalettes();
    EbtResetDrafts();
    SetSaveBlocksPointers(0);
    ResetMenuAndMonGlobals();
    Save_ResetSaveCounters();
    gSaveFileStatus = EbtCheckFlash();
    if (gSaveFileStatus == SAVE_STATUS_OK && !EbtLoadChecked())
        gSaveFileStatus = SAVE_STATUS_CORRUPT;
    if (gSaveFileStatus != SAVE_STATUS_OK)
        Sav2_ClearSetDefault();
    EbtLoadOptions(gSaveFileStatus == SAVE_STATUS_OK);
    InitHeap(gHeap, HEAP_SIZE);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, &sBg, 1);
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    InitWindows(sWindows);
    DeactivateAllTextPrinters();
    PutWindowTilemap(0);
    LoadPalette(sColors, 0, sizeof(sColors));
    memset(&sUI, 0, sizeof(sUI));
    memset(sUI.name, EOS, sizeof(sUI.name));
    sUI.saved = gSaveFileStatus == SAVE_STATUS_OK;
    sUI.lang = EBT_LANGUAGE;
    UI.sort = PREF(SORT);
    for (i = 0; i < 2; i++)
    {
        id = CreateTrainerSprite(FacilityClassToPicIndex(i ? FACILITY_CLASS_MAY : FACILITY_CLASS_BRENDAN),
                                 68+i*104, 78, 0, &gDecompressionBuffer[i*TRAINER_PIC_SIZE]);
        sUI.sprites[i] = id;
        gSprites[id].callback = SpriteCallbackDummy;
        gSprites[id].oam.priority = 0;
    }
    DrawPage();
    BuildOamBuffer();
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetVBlankCallback(EbtVBlank);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    ShowBg(0);
    PlayNewMapMusic(sUI.saved && EbtRoute() ? MUS_B_PALACE : MUS_B_TOWER);
    SetMainCallback2(CB2_EbtMenu);
}

static void Depart(bool8 resume)
{
    sUI.resume = resume;
    sUI.page = FADE;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void EnterField(void)
{
    SetVBlankCallback(NULL);
    FreeAllWindowBuffers();
    ResetSpriteData();
    FreeAllSpritePalettes();
    if (!sUI.resume)
    {
        Sav2_ClearSetDefault();
        EbtSetProfile(sUI.lang);
        PREF(LANG) = sUI.lang;
        gSaveBlock2Ptr->playerGender = sUI.gender;
        memcpy(gSaveBlock2Ptr->playerName, sUI.name, sizeof(sUI.name));
    }
    SetMainCallback2(sUI.resume ? CB2_ContinueSavedGame : CB2_NewGame);
}

static void NameInput(void)
{
    sUI.error = 0;
    if (JOY_NEW(B_BUTTON))
    {
        if (sUI.count)
            sUI.name[--sUI.count] = EOS;
        else
            sUI.page = AVATAR;
    }
    else if (JOY_NEW(START_BUTTON))
    {
        if (sUI.count)
            sUI.page = CONFIRM;
        else
            sUI.error = NO_NAME;
    }
    else if (JOY_NEW(SELECT_BUTTON))
        sUI.lower ^= 1;
    else if (JOY_NEW(A_BUTTON))
    {
        if (sUI.count < PLAYER_NAME_LENGTH)
            sUI.name[sUI.count++] = sKeys[sUI.lower][sUI.key];
        else
            sUI.error = FULL_NAME;
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
        sUI.key = sUI.key / 10 * 10 + (sUI.key+1)%10;
    else if (JOY_REPEAT(DPAD_LEFT))
        sUI.key = sUI.key / 10 * 10 + (sUI.key+9)%10;
    else if (JOY_REPEAT(DPAD_DOWN))
        sUI.key = (sUI.key+10)%40;
    else if (JOY_REPEAT(DPAD_UP))
        sUI.key = (sUI.key+30)%40;
}

static void CB2_EbtMenu(void)
{
    bool8 change = JOY_NEW(A_BUTTON | B_BUTTON | SELECT_BUTTON | START_BUTTON) || JOY_REPEAT(DPAD_ANY);
    if (sUI.page == SETTINGS)
    {
        if (EbtSettingsKey())
        {
            if (!EbtSettingsInput())
            {
                sUI.page = TITLE;
                StartTimer1();
                DrawPage();
                return;
            }
            EbtSettingsDraw();
            CopyWindowToVram(0,COPYWIN_FULL);
        }
        EbtSettingsTick();
        return;
    }
    if (sUI.page == FADE)
    {
        if (!UpdatePaletteFade())
            EnterField();
        return;
    }
    UpdatePaletteFade();
    if (sUI.page == INTRO && (++sUI.ticks >= 55 || change))
    {
        sUI.page = TITLE;
        StartTimer1();
        DrawPage();
    }
    else if (sUI.page == TITLE)
    {
        // Pulse the gold reflections without redrawing the background.
        u8 phase = (sUI.ticks++ >> 2) & 31;
        if (phase > 15)
            phase = 31 - phase;
        gPlttBufferFaded[9] = RGB(31, 16 + phase / 2, 4 + phase / 2);
        if (JOY_NEW(SELECT_BUTTON) && (sUI.saved || gSaveFileStatus == SAVE_STATUS_EMPTY))
        {
            sUI.page = SETTINGS;
            EbtShowSettings(SETTINGS_TITLE);
            EbtSettingsDraw();
            CopyWindowToVram(0,COPYWIN_FULL);
        }
        else if (JOY_NEW(START_BUTTON | A_BUTTON))
        {
            SeedRngAndSetTrainerId();
            sUI.choice = sUI.saved ? 0 : sUI.lang;
            sUI.page = sUI.saved ? PROFILE : gSaveFileStatus == SAVE_STATUS_EMPTY ? LANGUAGE : BLOCKED;
            PlaySE(SE_SELECT);
            DrawPage();
        }
    }
    else if (change && sUI.page != INTRO)
    {
        switch (sUI.page)
        {
        case LANGUAGE:
            if (JOY_NEW(B_BUTTON))
                sUI.page = TITLE;
            else if (JOY_NEW(A_BUTTON))
            {
                sUI.lang = sUI.choice;
                sUI.choice = 0;
                sUI.page = PROFILE;
            }
            else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN))
                sUI.choice ^= 1;
            break;
        case PROFILE:
            if (JOY_NEW(B_BUTTON))
            {
                sUI.page = sUI.saved ? TITLE : LANGUAGE;
                sUI.choice = sUI.lang;
            }
            else if (JOY_NEW(A_BUTTON))
            {
                if (sUI.saved && !sUI.choice)
                    Depart(TRUE);
                else
                    sUI.page = AVATAR;
            }
            else if (sUI.saved && JOY_REPEAT(DPAD_UP | DPAD_DOWN))
                sUI.choice ^= 1;
            break;
        case AVATAR:
            if (JOY_NEW(B_BUTTON))
                sUI.page = PROFILE;
            else if (JOY_NEW(A_BUTTON))
                sUI.page = KEYBOARD;
            else if (JOY_REPEAT(DPAD_LEFT | DPAD_RIGHT))
                sUI.gender ^= 1;
            break;
        case KEYBOARD:
            NameInput();
            break;
        case CONFIRM:
            if (JOY_NEW(B_BUTTON))
                sUI.page = KEYBOARD;
            else if (JOY_NEW(A_BUTTON))
                Depart(FALSE);
            break;
        case BLOCKED:
            if (JOY_NEW(SELECT_BUTTON))
                sUI.lang ^= 1;
            if (JOY_NEW(B_BUTTON))
                sUI.page = TITLE;
            break;
        }
        if (sUI.page == TITLE)
            StartTimer1();
        PlaySE(sUI.error ? SE_FAILURE : SE_SELECT);
        if (sUI.page != FADE)
            DrawPage();
    }
    AnimateSprites();
    BuildOamBuffer();
}

enum { PANEL, ASK_SAVE, ASK_QUIT, SAVED, FAILED, WRITING };

static void FieldText(u8 window, u8 x, u8 y, const u8 *str)
{
    u8 colors[3] = {I_CLEAR, I_WHITE, I_INK};
    if (y <= 2)
        colors[1] = I_MINT;
    else if (x >= 99)
        colors[1] = I_SAND;
    AddTextPrinterParameterized3(window, FONT_NORMAL, x, y, colors, TEXT_SKIP_DRAW, str);
}

static void DrawPanel(u8 id)
{
    s16 *d = gTasks[id].data;
    u8 win = d[0], row;
    EbtApplyTheme(BG_PLTT_ID(15));
    FillWindowPixelBuffer(win, PIXEL_FILL(I_DARK));
    FillWindowPixelRect(win, PIXEL_FILL(I_BAY), 0, 0, 160, 20);
    FieldText(win, 8, 2, gSaveBlock2Ptr->playerName);
    if (d[2] == PANEL && EbtOnCoast())
        FieldText(win, 99, 2, L(MAP_SHORTCUT));
    else
        FieldText(win, 117, 2, sBadge);
    FillWindowPixelRect(win, PIXEL_FILL(I_TEAL), 0, 20, 160, 1);
    if (d[2] == PANEL)
    {
        for (row = 0; row <= MENU_CLOSE - MENU_SETTINGS; row++)
        {
            u8 y = 23+row*17;
            if (row == d[1])
            {
                FillWindowPixelRect(win, PIXEL_FILL(I_CYAN), 2, y, 156, 17);
                FillWindowPixelRect(win, PIXEL_FILL(I_GOLD), 2, y, 3, 17);
                FieldText(win, 7, y, sArrow);
            }
            FieldText(win, 18, y, Label(MENU_SETTINGS+row));
        }
        FieldText(win, 99, 23, sLanguages[sUI.lang]);
        FieldText(win, 99, 108, sRoutes[EbtRoute()][sUI.lang]);
    }
    else if (d[2] == ASK_QUIT || d[2] == ASK_SAVE)
    {
        FieldText(win, 6, 33, Label(d[2] == ASK_QUIT ? TITLE_CONFIRM : SAVE_CONFIRM));
        if (d[2] == ASK_SAVE && gDifferentSaveFile && sUI.saved)
            FieldText(win, 3, 54, Label(ERASE_WARNING));
        FieldText(win, 8, 97, sOk);
        FieldText(win, 82, 97, Label(BACK));
    }
    else if (d[2] == WRITING)
        FieldText(win, 6, 46, sUI.lang ? sWritingEn : sWritingFr);
    else
    {
        FieldText(win, 6, 46, Label(d[2] == SAVED ? SAVE_OK : SAVE_ERROR));
        FieldText(win, 8, 97, sOk);
    }
    CopyWindowToVram(win, COPYWIN_FULL);
}

bool8 EbtOverwritesProfile(void)
{
    return gDifferentSaveFile && sUI.saved;
}

bool8 EbtSaveProfile(void)
{
    u32 before = gSaveCounter;
    if (EbtCheckFlash() != (sUI.saved ? SAVE_STATUS_OK : SAVE_STATUS_EMPTY) || !EbtGenerationIs(before))
        return FALSE;
    if (!EbtSyncLanguage())
        return FALSE;
    EbtSealArchive(before + 1);
    SaveMapView();
    HandleSavingData(SAVE_NORMAL);
    if (gDamagedSaveSectors || gSaveCounter != before + 1
     || EbtCheckFlash() != SAVE_STATUS_OK || !EbtGenerationIs(before + 1))
        return FALSE;
    sUI.saved = TRUE;
    gSaveFileStatus = SAVE_STATUS_OK;
    gDifferentSaveFile = FALSE;
    return TRUE;
}

static void Task_EbtPanel(u8 taskId)
{
    s16 *d = gTasks[taskId].data;
    if (d[2] == WRITING)
    {
        if (d[3]++ < 2)
            return;
        d[2] = EbtSaveProfile() ? SAVED : FAILED;
        PlaySE(d[2] == SAVED ? SE_SAVE : SE_FAILURE);
        DrawPanel(taskId);
        return;
    }
    if (d[2] == PANEL && JOY_NEW(R_BUTTON) && EbtOnCoast())
    {
        ClearStdWindowAndFrameToTransparent(d[0], TRUE);
        RemoveWindow(d[0]);
        DestroyTask(taskId);
        EbtOpenMap();
        return;
    }
    if (!JOY_NEW(A_BUTTON | B_BUTTON | START_BUTTON) && !JOY_REPEAT(DPAD_ANY))
        return;
    PlaySE(SE_SELECT);
    if (d[2] != PANEL)
    {
        if (JOY_NEW(A_BUTTON))
        {
            if (d[2] == ASK_QUIT)
            {
                DoSoftReset();
                return;
            }
            d[3] = 0;
            d[2] = d[2] == ASK_SAVE ? WRITING : PANEL;
        }
        else if (JOY_NEW(B_BUTTON))
            d[2] = PANEL;
    }
    else if (JOY_NEW(B_BUTTON | START_BUTTON) || (d[1] == MENU_CLOSE - MENU_SETTINGS && JOY_NEW(A_BUTTON)))
    {
        ClearStdWindowAndFrameToTransparent(d[0], TRUE);
        RemoveWindow(d[0]);
        DestroyTask(taskId);
        ScriptContext_Enable();
        return;
    }
    else if (JOY_REPEAT(DPAD_UP))
        d[1] = (d[1]+6)%7;
    else if (JOY_REPEAT(DPAD_DOWN))
        d[1] = (d[1]+1)%7;
    else if (JOY_NEW(A_BUTTON | DPAD_LEFT | DPAD_RIGHT))
    {
        if (!JOY_NEW(A_BUTTON))
            return;
        switch (d[1]+MENU_SETTINGS)
        {
        case MENU_SETTINGS:
        case MENU_PROFILE:
        case MENU_RECORDS:
        case MENU_ROUTE:
        {
            u8 action = d[1]+MENU_SETTINGS;
            ClearStdWindowAndFrameToTransparent(d[0], TRUE);
            RemoveWindow(d[0]);
            DestroyTask(taskId);
            if (action == MENU_SETTINGS)
                EbtShowSettings(SETTINGS_FIELD);
            else if (action == MENU_PROFILE)
                UiOpen(ST_PROFILE);
            else if (action == MENU_RECORDS)
                EbtOpenRecords();
            else
                EbtOpenRoute();
            return;
        }
        case MENU_SAVE:
        case MENU_TITLE:
            d[2] = d[1]+MENU_SETTINGS == MENU_SAVE ? ASK_SAVE : ASK_QUIT;
            break;
        }
    }
    DrawPanel(taskId);
}

void EbtOpenMenu(void)
{
    u8 win = AddWindow(&sPanel);
    u8 id;
    if (win == WINDOW_NONE)
    {
        ScriptContext_Enable();
        return;
    }
    id = CreateTask(Task_EbtPanel, 0x50);
    gTasks[id].data[0] = win;
    DrawStdWindowFrame(win, FALSE);
    PutWindowTilemap(win);
    DrawPanel(id);
}
