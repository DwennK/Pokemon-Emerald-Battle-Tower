#include "global.h"
#include "ebt.h"
#include "ebt_settings.h"
#include "agb_flash.h"
#include "gba/flash_internal.h"
#include "save.h"
#include "m4a.h"
#include "sound.h"
#include "ebt_preferences.h"

EWRAM_DATA u8 gEbtOptions[OPT_COUNT] = {0};
EWRAM_DATA u8 gEbtGain[3] = {0};

// Fixed byte layout, CRC including schema, generation and all settings.
// These are the two unused special sectors, outside both progress slots.
#define PREF_SECTOR SECTOR_ID_TRAINER_HILL
#define PREF_SIZE (8 + OPT_COUNT)
static const u8 sMagic[] = {'E','B','T','P',1};
static EWRAM_DATA u8 sBank = 0;
static EWRAM_DATA u8 sGeneration = 0;
static EWRAM_DATA u8 sStoredLanguage = 0;

static const u8 sDefaults[OPT_COUNT] = {
    0,2,0,0,1,0,1,
    0,1,1,0,0,0,0,0,1,1,0,
    10,10,10,10,0,1,0,
    0,0,1,1,0
};
const u8 gEbtLimits[OPT_COUNT] = {
    3,4,2,2,3,4,2,
    4,3,2,2,3,2,2,3,2,2,2,
    11,11,11,11,2,2,8,
    5,20,3,2,1
};

static const u8 sPresetKeys[] = {
    OPT_DIALOG, OPT_SPEED, OPT_BATTLE_TEXT, OPT_ANIM, OPT_INTRO, OPT_HP, OPT_BRIEF, OPT_TRANSITION, OPT_CURSOR, OPT_ALERT
};
static const u8 sPresets[][ARRAY_COUNT(sPresetKeys)] = {
    {2,0,1,1,0,0,0,1,0,0},
    {3,1,2,1,1,1,0,1,0,0},
    {3,3,2,0,1,2,1,2,0,0}
};

void EbtPreset(u8 profile)
{
    u8 i;
    for (i = 0; i < ARRAY_COUNT(sPresetKeys); i++)
        gEbtOptions[sPresetKeys[i]] = sPresets[profile][i];
}

u8 EbtPresetId(void)
{
    u8 i, j;
    for (i = 0; i < ARRAY_COUNT(sPresets); i++)
    {
        for (j = 0; j < ARRAY_COUNT(sPresetKeys); j++)
            if (gEbtOptions[sPresetKeys[j]] != sPresets[i][j])
                break;
        if (j == ARRAY_COUNT(sPresetKeys))
            return i;
    }
    return 3;
}

void EbtResetOptions(void)
{
    u8 language = PREF(LANG);
    memcpy(gEbtOptions, sDefaults, OPT_COUNT);
    PREF(LANG) = language;
}

s8 EbtFadeDelay(void)
{
    return PREF(TRANSITION) == 2 ? -13 : PREF(TRANSITION) ? -3 : 0;
}

void EbtApplyOptions(void)
{
    u8 i;
    EbtSetLanguage(PREF(LANG));
    EbtSetSpeed(PREF(SPEED) + 1);
    gSaveBlock2Ptr->optionsBattleSceneOff = !PREF(ANIM);
    gSaveBlock2Ptr->optionsSound = PREF(STEREO);
    gSaveBlock2Ptr->optionsWindowFrameType = PREF(FRAME);
    SetPokemonCryStereo(PREF(STEREO));
    for (i = 0; i < 3; i++)
        gEbtGain[i] = (PREF(MASTER) * gEbtOptions[OPT_MUSIC + i] * 128 + 50) / 100;
    EbtRefreshMix();
}

static u32 OptionsCrc(const u8 *data)
{
    u32 crc = 0xffffffff;
    u8 i, j;
    for (i = 0; i < PREF_SIZE; i++)
    {
        crc ^= data[i];
        for (j = 0; j < 8; j++)
            crc = (crc >> 1) ^ ((crc & 1) ? 0xedb88320 : 0);
    }
    return ~crc;
}

bool8 EbtOptionsSector(const u8 *data)
{
    u16 i;
    // A torn settings record must never invalidate the two progress slots.
    // Only accept our header (or its interrupted prefix) and an erased tail.
    for (i = 0; i < sizeof(sMagic); i++)
    {
        if (data[i] == 0xff)
            break;
        if (data[i] != sMagic[i])
            return FALSE;
    }
    if (i == sizeof(sMagic))
        i = PREF_SIZE + 4;
    for (; i < SECTOR_SIZE; i++)
        if (data[i] != 0xff)
            return FALSE;
    return TRUE;
}

static bool8 Valid(const u8 *data)
{
    u32 crc;
    u8 i;
    if (memcmp(data, sMagic, sizeof(sMagic)) || data[6] != OPT_COUNT)
        return FALSE;
    memcpy(&crc, data + PREF_SIZE, 4);
    if (OptionsCrc(data) != crc)
        return FALSE;
    for (i = 0; i < OPT_COUNT; i++)
        if (data[8+i] >= gEbtLimits[i])
            return FALSE;
    return TRUE;
}

void EbtLoadOptions(bool8 existing)
{
    u8 i;
    u8 *data = gSaveDataBuffer.data;
    memcpy(gEbtOptions, sDefaults, OPT_COUNT);
    sBank = 1;
    sGeneration = 0;
    sStoredLanguage = 0xff;
    if (existing)
    {
        PREF(LANG) = EBT_LANGUAGE;
        PREF(ANIM) = !gSaveBlock2Ptr->optionsBattleSceneOff;
        PREF(STEREO) = gSaveBlock2Ptr->optionsSound;
        PREF(SPEED) = EbtSpeed() - 1;
    }
    if (existing || gSaveFileStatus == SAVE_STATUS_EMPTY)
    {
        bool8 found = FALSE;
        for (i = 0; i < 2; i++)
        {
            ReadFlash(PREF_SECTOR+i, 0, data, SECTOR_SIZE);
            if (Valid(data) && (!found || data[5] == (u8)(sGeneration + 1)))
            {
                memcpy(gEbtOptions, data + 8, OPT_COUNT);
                sGeneration = data[5];
                sBank = i;
                sStoredLanguage = PREF(LANG);
                found = TRUE;
            }
        }
    }
    EbtApplyOptions();
}

bool8 EbtSaveOptions(void)
{
    u8 *data = gSaveDataBuffer.data;
    u8 next = sBank ^ 1;
    u32 crc;
    u8 status = EbtCheckFlash();
    if ((status != SAVE_STATUS_OK && status != SAVE_STATUS_EMPTY) || status != gSaveFileStatus)
        return FALSE;
    memset(&gSaveDataBuffer, 0xff, SECTOR_SIZE);
    memcpy(data, sMagic, sizeof(sMagic));
    data[5] = sGeneration + 1;
    data[6] = OPT_COUNT;
    memcpy(data + 8, gEbtOptions, OPT_COUNT);
    crc = OptionsCrc(data);
    memcpy(data + PREF_SIZE, &crc, 4);
    if (ProgramFlashSectorAndVerify(PREF_SECTOR+next, data))
        return FALSE;
    ReadFlash(PREF_SECTOR+next, 0, data, SECTOR_SIZE);
    if (!Valid(data) || data[5] != (u8)(sGeneration+1) || memcmp(data+8,gEbtOptions,OPT_COUNT))
        return FALSE;
    sGeneration++;
    sBank = next;
    sStoredLanguage = PREF(LANG);
    return TRUE;
}

// New-game language selection can supersede an earlier title preference.
// A profile with no independent settings still uses its original language byte.
bool8 EbtSyncLanguage(void)
{
    return sStoredLanguage == 0xff || sStoredLanguage == PREF(LANG) || EbtSaveOptions();
}
