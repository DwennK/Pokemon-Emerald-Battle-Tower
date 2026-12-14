#include "global.h"
#include "ebt_ui.h"
#include "ebt_preferences.h"
#include "ebt_archive.h"
#include "constants/species.h"
#include "constants/characters.h"
#include "palette.h"
#include "window.h"
#include "text_window.h"
#include "m4a.h"
#include "save.h"

// Label and help share the option ID. Values are shared by the filter menu.
struct Choice {
    u8 name[2][24];
    u8 help[2][48];
};
static const struct Choice sChoices[OPT_COUNT] = {
    [OPT_PROFILE] = {{_("Profil"), _("Preset")},
                    {_("Change le rythme en une fois."), _("Change pace in one step.")}},
    [OPT_DIALOG] = {{_("Dialogues"), _("Dialogue")},
                    {_("Bienvenue sur l'île de la Tour !"), _("Welcome to the Tower island!")}},
    [OPT_LANG] = {{_("Langue"), _("Language")},
                    {_("Textes, menus et noms des Pokémon."), _("Text, menus and Pokémon names.")}},
    [OPT_WALK] = {{_("Déplacement"), _("Movement")},
                    {_("Maintiens B pour inverser l'allure."), _("Hold B to reverse your pace.")}},
    [OPT_SCROLL] = {{_("Navigation"), _("Scrolling")},
                    {_("Vitesse de défilement des locations."), _("Scroll speed in the rental list.")}},
    [OPT_SORT] = {{_("Tri des locations"), _("Rental order")},
                    {_("Tri initial des Pokémon à louer."), _("Initial order of rental Pokémon.")}},
    [OPT_POSITION] = {{_("Garder la position"), _("Remember row")},
                    {_("Rouvre la liste au dernier Pokémon."), _("Return to the last rental viewed.")}},
    [OPT_SPEED] = {{_("Vitesse"), _("Battle speed")},
                    {_("Rythme des tours, sans accélérer le son."), _("Turn speed without speeding up audio.")}},
    [OPT_BATTLE_TEXT] = {{_("Texte de combat"), _("Battle text")},
                    {_("Pikachu utilise Tonnerre !"), _("Pikachu used Thunderbolt!")}},
    [OPT_ANIM] = {{_("Animations"), _("Animations")},
                    {_("Montre les effets des capacités."), _("Show move animations.")}},
    [OPT_INTRO] = {{_("Introduction"), _("Introduction")},
                    {_("Durée de la présentation des équipes."), _("Length of the team introduction.")}},
    [OPT_HP] = {{_("Barre de PV"), _("HP bar")},
                    {_("Vitesse de variation des PV."), _("How quickly the HP bar moves.")}},
    [OPT_BRIEF] = {{_("Messages"), _("Messages")},
                    {_("Réduit les pauses des annonces courantes."), _("Shorten routine message pauses.")}},
    [OPT_CURSOR] = {{_("Garder le curseur"), _("Remember move")},
                    {_("Retient la dernière attaque choisie."), _("Remember the last move selected.")}},
    [OPT_ALERT] = {{_("Alerte PV bas"), _("Low HP alert")},
                    {_("Signal quand les PV passent au rouge."), _("Warning when HP enters the red.")}},
    [OPT_CONFIRM] = {{_("Confirmer abandon"), _("Check forfeit")},
                    {_("Demande avant de quitter le combat."), _("Ask before forfeiting a battle.")}},
    [OPT_SHAKE] = {{_("Secousses"), _("Shaking")},
                    {_("Secousses lors des attaques."), _("Shaking during attacks.")}},
    [OPT_FLASH] = {{_("Flashs"), _("Flashes")},
                    {_("Atténue les éclats des attaques."), _("Reduce bright move effects.")}},
    [OPT_MASTER] = {{_("Volume général"), _("Master volume")},
                    {_("SELECT  Écouter un extrait."), _("SELECT  Play a sample.")}},
    [OPT_MUSIC] = {{_("Musique"), _("Music")},
                    {_("SELECT  Écouter le thème de combat."), _("SELECT  Preview battle music.")}},
    [OPT_FX] = {{_("Effets sonores"), _("Sound effects")},
                    {_("SELECT  Écouter un effet."), _("SELECT  Play a sound.")}},
    [OPT_CRY] = {{_("Cris Pokémon"), _("Pokémon cries")},
                    {_("SELECT  Écouter Pikachu."), _("SELECT  Hear Pikachu.")}},
    [OPT_STEREO] = {{_("Sortie"), _("Output")},
                    {_("Sortie audio de la console."), _("Console audio output.")}},
    [OPT_BEEP] = {{_("Sons des menus"), _("Menu sounds")},
                    {_("Son de sélection et ouverture du menu."), _("Selection and menu opening sounds.")}},
    [OPT_SONG] = {{_("Thème de combat"), _("Battle music")},
                    {_("SELECT  Écouter le morceau."), _("SELECT  Preview track.")}},
    [OPT_THEME] = {{_("Interface"), _("Interface")},
                    {_("Couleurs des menus de la Tour."), _("Tower menu colors.")}},
    [OPT_FRAME] = {{_("Cadre des dialogues"), _("Dialogue frame")},
                    {_("Bordure des panneaux et dialogues."), _("Frame for signs and dialogue.")}},
    [OPT_TRANSITION] = {{_("Transitions"), _("Transitions")},
                    {_("Fondus des menus de l'île."), _("Fades for island menus.")}},
    [OPT_HINT] = {{_("Aide des touches"), _("Control hints")},
                    {_("Affiche les raccourcis des menus."), _("Show menu button hints.")}},
    [OPT_RESET] = {{_("Rétablir les réglages"), _("Restore defaults")},
                    {_("Garde la langue et la progression."), _("Keep language and progress.")}},
};

enum { TAB_GAME, TAB_BATTLE, TAB_AUDIO, TAB_DISPLAY, TAB_COUNT };
static const u8 sTabs[][2][12] = {
    {_("Jeu"),_("Game")}, {_("Combat"),_("Battle")}, {_("Audio"),_("Audio")}, {_("Affichage"),_("Display")}
};
static const u8 sFirst[] = {OPT_PROFILE,OPT_SPEED,OPT_MASTER,OPT_THEME,OPT_COUNT};
static const u8 sProfiles[][2][16] = {
    {_("Classique"),_("Classic")}, {_("Rapide"),_("Fast")}, {_("Turbo"),_("Turbo")}, {_("Personnel"),_("Custom")}
};
static const u8 sPace[][2][16] = {
    {_("Lent"),_("Slow")}, {_("Normal"),_("Normal")}, {_("Rapide"),_("Fast")}, {_("Instantané"),_("Instant")}
};
static const u8 sSort[][2][16] = {
    {_("Numéro"),_("Number")}, {_("Nom"),_("Name")}, {_("Type"),_("Type")}, {_("Niveau"),_("Level")}
};
static const u8 sThemes[][2][16] = {
    {_("Classique"),_("Classic")}, {_("Océan"),_("Ocean")}, {_("Émeraude"),_("Emerald")},
    {_("Nuit"),_("Night")}, {_("Or"),_("Gold")}
};
static const u8 sMusic[][2][16] = {
    {_("Auto"),_("Auto")}, {_("Aléatoire"),_("Random")}, {_("Dresseur"),_("Trainer")},
    {_("Rival"),_("Rival")}, {_("Arène"),_("Gym")}, {_("Ligue"),_("League")},
    {_("Maître"),_("Champion")}, {_("Zone"),_("Frontier")}
};
static const u16 sTracks[] = {
    MUS_VS_TRAINER, MUS_VS_RIVAL, MUS_VS_GYM_LEADER, MUS_VS_ELITE_FOUR, MUS_VS_CHAMPION, MUS_VS_FRONTIER_BRAIN
};
static const u8 sSpeed[][4] = {_("×1"),_("×2"),_("×3"),_("×4")};
static const u8 sAlert[][2][16] = {
    {_("Continue"),_("Continuous")}, {_("Une fois"),_("Once")}, {_("Non"),_("Off")}
};
static const u8 sScroll[][2][16] = {
    {_("Normale"),_("Normal")}, {_("Rapide"),_("Fast")}, {_("Très rapide"),_("Very fast")}
};
static const u8 sHint[][44] = {_("L R  Onglets    A  Modifier    B  Retour"),_("L R  Tabs    A  Change    B  Back")};
static const u8 sTitle[][16] = {_("Paramètres"),_("Settings")};
static const u8 sCancel[][32] = {_("A  Confirmer     B  Annuler"),_("A  Confirm     B  Cancel")};
static const u8 sQuestion[][40] = {_("Revenir aux réglages de départ ?"),_("Restore default settings?")};
static const u8 sFailed[][40] = {_("Échec de l'écriture des réglages"),_("Could not save settings")};
static const u8 sRetry[][40] = {_("A  Réessayer    B  Annuler"),_("A  Retry    B  Discard")};
static const u8 sLeft[] = _("<");
static const u8 sRight[] = _(">");
static const u8 sPercent[] = _("%");
static const u8 sBack[][16] = {_("B  Retour"),_("B  Back")};
static const u8 sProfile[][16] = {_("Profil"),_("Profile")};
static const u8 sFields[][2][24] = {
    {_("Parcours"),_("Route")}, {_("Trophées"),_("Trophies")}, {_("Victoires"),_("Wins")},
    {_("Défaites"),_("Losses")}, {_("Victoires parfaites"),_("Perfect wins")}, {_("Tours joués"),_("Turns played")}
};
static const u8 sRoutes[][2][12] = {{_("Soleil"),_("Sun")},{_("Lune"),_("Moon")}};
static const u8 sStats[] = {STAT_EBT_WINS,STAT_EBT_LOSSES,STAT_EBT_PERFECT,STAT_EBT_TURNS};

enum { EDIT, ASK_RESET, ERROR_WRITE };
struct SettingsScreen {
    u8 origin, tab, row, mode, tick, length;
    u8 before[OPT_COUNT];
    u16 music;
    bool8 listening;
};
static EWRAM_DATA struct SettingsScreen sScreen = {0};
#define SCREEN sScreen
#define LANG EBT_LANGUAGE


const u8 *EbtSortLabel(u8 index)
{
    return sSort[index][LANG];
}

u16 EbtMusicChoice(u16 original, bool8 preview)
{
    // Never consume a battle RNG draw for music.
    if (PREF(SONG) == 0)
        return original;
    if (PREF(SONG) == 1)
        return sTracks[(gMain.vblankCounter1 + (preview ? 1 : 0)) % ARRAY_COUNT(sTracks)];
    return sTracks[PREF(SONG)-2];
}

static const u8 sEnglish[] = _("English");
static const u8 sFrench[] = _("Français");
static const u8 sMono[] = _("Mono");
static const u8 sAccept[] = _("A");
static const u8 sValueWalk[][16] = {_("Marche"),_("Walk")};
static const u8 sValueRun[][16] = {_("Course"),_("Run")};
static const u8 sValueShort[][16] = {_("Courte"),_("Short")};
static const u8 sValueFull[][16] = {_("Complète"),_("Full")};
static const u8 sValueEssential[][16] = {_("Essentiels"),_("Essential")};
static const u8 sValueAll[][16] = {_("Complets"),_("Full")};
static const u8 sValueReduced[][16] = {_("Réduits"),_("Reduced")};
static const u8 sValueNormal[][16] = {_("Normaux"),_("Normal")};
static const u8 sValueStereo[][16] = {_("Stéréo"),_("Stereo")};
static const u8 sValueOn[][16] = {_("Oui"),_("On")};
static const u8 sValueOff[][16] = {_("Non"),_("Off")};

static const u8 *Value(u8 id, u8 *buf)
{
    u8 v = gEbtOptions[id];
    switch (id)
    {
    case OPT_PROFILE: return sProfiles[EbtPresetId()][LANG];
    case OPT_DIALOG: return sPace[v][LANG];
    case OPT_LANG: return v ? sEnglish : sFrench;
    case OPT_WALK: return v ? sValueWalk[LANG] : sValueRun[LANG];
    case OPT_SCROLL: return sScroll[v][LANG];
    case OPT_SORT: return EbtSortLabel(v);
    case OPT_SPEED: return sSpeed[v];
    case OPT_BATTLE_TEXT: case OPT_HP: case OPT_TRANSITION: return sPace[v+1][LANG];
    case OPT_INTRO: return v ? sValueShort[LANG] : sValueFull[LANG];
    case OPT_BRIEF: return v ? sValueEssential[LANG] : sValueAll[LANG];
    case OPT_ALERT: return sAlert[v][LANG];
    case OPT_FLASH: return v ? sValueReduced[LANG] : sValueNormal[LANG];
    case OPT_MASTER: case OPT_MUSIC: case OPT_FX: case OPT_CRY:
        StringCopy(ConvertIntToDecimalStringN(buf,10*v,STR_CONV_MODE_LEFT_ALIGN,3),sPercent);
        return buf;
    case OPT_STEREO: return v ? sValueStereo[LANG] : sMono;
    case OPT_SONG: return sMusic[v][LANG];
    case OPT_THEME: return sThemes[v][LANG];
    case OPT_FRAME:
        if (!v) return sThemes[0][LANG];
        ConvertIntToDecimalStringN(buf,v+1,STR_CONV_MODE_LEADING_ZEROS,2);
        return buf;
    case OPT_RESET: return sAccept;
    default: return v ? sValueOn[LANG] : sValueOff[LANG];
    }
}

void EbtDrawProfile(void)
{
    u8 i;
    UiBegin(sProfile[LANG],gSaveBlock2Ptr->playerName,sBack[LANG]);
    for (i=0; i<6; i++)
    {
        u8 y = 22 + 20*i;
        UiCard(6,y,228,18,i & 1 ? I_DARK : I_ROW);
        UiPrint(14,y+2,I_ICE,sFields[i][LANG]);
        if (!i)
            UiRight(222,y+2,I_SAND,sRoutes[EbtRoute()][LANG]);
        else if (i == 1)
            UiRatio(222,y+2,I_GOLD,EbtTrophyCount(EbtRoute()),EBT_EVENTS);
        else
            UiNumber(222,y+2,I_MINT,EbtStat(EbtRoute(),sStats[i-2]));
    }
}

static u8 Current(void)
{
    return sFirst[SCREEN.tab] + SCREEN.row;
}

static bool8 Sample(void)
{
    return Current() == OPT_DIALOG || Current() == OPT_BATTLE_TEXT;
}

static u8 VisibleRows(void)
{
    return sFirst[SCREEN.tab+1] - sFirst[SCREEN.tab];
}

static u8 Top(void)
{
    u8 first = SCREEN.row < 3 ? 0 : SCREEN.row - 2;
    if (first+5 > VisibleRows())
        first = VisibleRows()-5;
    return first;
}

static void Help(void)
{
    const u8 *line = sChoices[Current()].help[LANG];
    u8 buffer[48];
    UiBox(4,118,232,24,I_BAY);
    UiBox(4,118,2,24,I_TEAL);
    if (Sample())
    {
        StringCopyN(buffer,line,SCREEN.length);
        buffer[SCREEN.length] = EOS;
        line = buffer;
    }
    UiFit(12,123,Current() == OPT_FRAME ? 190 : 217,I_ICE,line);
    if (Current() == OPT_FRAME && PREF(FRAME))
    {
        // Preview the native nine-tile frame with its own BG palette.
        const struct TilesPal *frame = GetWindowFrameTilesPal(PREF(FRAME));
        u8 row;
        LoadPalette(frame->pal,BG_PLTT_ID(1),32);
        for (row = 0; row < 3; row++)
            CpuCopy16(frame->tiles + row*96, gWindows[0].tileData + ((15+row)*30+26)*32,96);
        PutWindowRectTilemapOverridePalette(0,26,15,3,3,1);
    }
}

static void DrawTab(u8 tab)
{
    static const u8 marks[TAB_COUNT][7] = {
        {28,28,127,119,127,28,28},
        {62,107,107,62,8,8,62},
        {15,9,9,9,57,59,48},
        {127,65,85,65,127,8,62}
    };
    u8 x = 3+tab*59;
    u8 ink = tab == SCREEN.tab ? I_INK : I_GRAY;
    u8 row, col;
    UiBox(x,19,57,15,tab == SCREEN.tab ? I_MINT : I_ROW);
    for (row = 0; row < 7; row++)
        for (col = 0; col < 7; col++)
            if (marks[tab][row] & (64 >> col))
                UiBox(x+3+col,23+row,1,1,ink);
    UiCenter(x+33,19,ink,sTabs[tab][LANG]);
}

void EbtSettingsDraw(void)
{
    u8 i, first = Top();
    PutWindowTilemap(0);
    UiBegin(sTitle[LANG],sProfiles[EbtPresetId()][LANG],sHint[LANG]);
    for (i=0; i<TAB_COUNT; i++)
        DrawTab(i);
    for (i=0; i<5; i++)
    {
        u8 id = sFirst[SCREEN.tab]+first+i;
        u8 y = 36+16*i;
        u8 buf[12];
        bool8 selected = id == Current();
        const u8 *value = Value(id,buf);
        u8 color = selected ? I_INK : I_ICE;
        UiCard(4,y,225,15,selected ? I_GOLD : i & 1 ? I_DARK : I_ROW);
        UiFit(10,y,119,color,sChoices[id].name[LANG]);
        UiCenter(179,y,selected ? I_INK : I_MINT,value);
        if (selected && id != OPT_RESET)
        {
            UiPrint(130,y,I_INK,sLeft);
            UiPrint(218,y,I_INK,sRight);
        }
        if (id >= OPT_MASTER && id <= OPT_CRY)
        {
            UiBox(139,y+13,80,1,I_BLUE);
            UiBox(139,y+13,8*gEbtOptions[id],1,selected ? I_INK : I_MINT);
        }
    }
    UiBox(232,36,3,79,I_ROW);
    UiBox(232,36+first*79/VisibleRows(),3,395/VisibleRows(),I_MINT);
    Help();
    if (SCREEN.mode != EDIT)
    {
        UiCard(9,47,222,61,I_INK);
        UiCard(11,49,218,57,I_BAY);
        UiCenter(120,58,I_SAND,SCREEN.mode == ASK_RESET ? sQuestion[LANG] : sFailed[LANG]);
        UiCenter(120,81,I_WHITE,SCREEN.mode == ASK_RESET ? sCancel[LANG] : sRetry[LANG]);
    }
}

static void ResetPreview(void)
{
    u8 pace = Current() == OPT_DIALOG ? PREF(DIALOG) : PREF(BATTLE_TEXT)+1;
    SCREEN.tick = 0;
    SCREEN.length = Sample() && pace == 3 ? StringLength(sChoices[Current()].help[LANG]) : 0;
}

void EbtSettingsTick(void)
{
    static const u8 delay[] = {8,4,1,1};
    u8 pace = Current() == OPT_DIALOG ? PREF(DIALOG) : PREF(BATTLE_TEXT)+1;
    if (SCREEN.mode != EDIT)
        return;
    SCREEN.tick++;
    if (Current() != OPT_RESET && !(SCREEN.tick & 15))
    {
        u8 offset = (SCREEN.tick >> 4) & 1;
        u8 y = 36 + 16*(SCREEN.row-Top());
        UiBox(128,y,10,13,I_GOLD);
        UiBox(216,y,11,13,I_GOLD);
        UiPrint(130-offset,y,I_INK,sLeft);
        UiPrint(218+offset,y,I_INK,sRight);
        CopyWindowRectToVram(0,COPYWIN_GFX,16,y/8,13,3);
    }
    if (Sample() && SCREEN.length < StringLength(sChoices[Current()].help[LANG])
     && SCREEN.tick % delay[pace] == 0)
    {
        SCREEN.length++;
        Help();
        CopyWindowRectToVram(0,COPYWIN_GFX,0,14,30,4);
    }
}

void EbtShowSettings(u8 origin)
{
    memset(&SCREEN,0,sizeof(SCREEN));
    SCREEN.origin = origin;
    SCREEN.music = GetCurrentMapMusic();
    memcpy(SCREEN.before,gEbtOptions,OPT_COUNT);
    if (origin == SETTINGS_FIELD)
        UiOpen(ST_SETTINGS);
    else if (origin == SETTINGS_BREAK)
        UiScene(ST_SETTINGS);
    else
        EbtApplyTheme(0);
}

static void Preview(void)
{
    switch (Current())
    {
    case OPT_CRY: case OPT_STEREO:
        PlayCry_NormalNoDucking(SPECIES_PIKACHU,0,120,10);
        break;
    case OPT_MUSIC: case OPT_SONG: case OPT_MASTER:
        SCREEN.listening = TRUE;
        PlayBGM(EbtMusicChoice(MUS_VS_TRAINER,TRUE));
        break;
    default:
        PlaySE(SE_NOTE_C);
        break;
    }
}

static bool8 CloseSettings(void)
{
    if (SCREEN.listening)
    {
        PlayBGM(SCREEN.music);
        SCREEN.listening = FALSE;
    }
    if (memcmp(SCREEN.before,gEbtOptions,OPT_COUNT) && !EbtSaveOptions())
    {
        SCREEN.mode = ERROR_WRITE;
        return TRUE;
    }
    PutWindowTilemap(0);
    if (SCREEN.origin == SETTINGS_FIELD)
        UiExit();
    else if (SCREEN.origin == SETTINGS_BREAK)
        UiScene(ST_BRIEF);
    else
        return FALSE;
    return TRUE;
}

bool8 EbtSettingsKey(void)
{
    return JOY_NEW(A_BUTTON | B_BUTTON | START_BUTTON | SELECT_BUTTON)
        || JOY_REPEAT(DPAD_ANY | L_BUTTON | R_BUTTON);
}

// FALSE only on return to the title screen. The desk handles its own redraws.
bool8 EbtSettingsInput(void)
{
    s8 delta = UiShoulders();
    u8 id = Current();
    if (SCREEN.mode != EDIT)
    {
        if (KEY(B_BUTTON))
        {
            if (SCREEN.mode == ERROR_WRITE)
            {
                memcpy(gEbtOptions,SCREEN.before,OPT_COUNT);
                EbtApplyOptions();
                EbtApplyTheme(0);
                return CloseSettings();
            }
            SCREEN.mode = EDIT;
        }
        else if (KEY(A_BUTTON))
        {
            if (SCREEN.mode == ERROR_WRITE)
                return CloseSettings();
            EbtResetOptions();
            UI.sort = PREF(SORT);
            SCREEN.mode = EDIT;
            EbtApplyOptions();
            EbtApplyTheme(0);
        }
        else
            return TRUE;
    }
    else if (KEY(B_BUTTON | START_BUTTON))
        return CloseSettings();
    else if (delta)
    {
        SCREEN.tab = UiNext(SCREEN.tab,delta,TAB_COUNT);
        SCREEN.row = 0;
    }
    else if (UiVertical())
        SCREEN.row = UiNext(SCREEN.row,UiVertical(),VisibleRows());
    else if (KEY(SELECT_BUTTON) && SCREEN.tab == TAB_AUDIO)
    {
        Preview();
        return TRUE;
    }
    else if (KEY(A_BUTTON) || UiHorizontal())
    {
        delta = UiHorizontal() < 0 ? -1 : 1;
        if (id == OPT_RESET)
        {
            if (KEY(A_BUTTON))
                SCREEN.mode = ASK_RESET;
        }
        else if (id == OPT_PROFILE)
        {
            u8 profile = EbtPresetId();
            EbtPreset(profile == 3 ? 0 : UiNext(profile,delta,3));
        }
        else
            gEbtOptions[id] = UiNext(gEbtOptions[id],delta,gEbtLimits[id]);
        EbtApplyOptions();
        EbtApplyTheme(0);
        if (id == OPT_SORT)
            UI.sort = PREF(SORT);
    }
    else
        return TRUE;
    ResetPreview();
    UiBeep();
    return TRUE;
}
