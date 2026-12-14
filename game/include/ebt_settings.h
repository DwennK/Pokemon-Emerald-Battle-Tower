#ifndef GUARD_EBT_SETTINGS_H
#define GUARD_EBT_SETTINGS_H

enum EbtOption {
    OPT_PROFILE, OPT_DIALOG, OPT_LANG, OPT_WALK, OPT_SCROLL, OPT_SORT, OPT_POSITION,
    OPT_SPEED, OPT_BATTLE_TEXT, OPT_ANIM, OPT_INTRO, OPT_HP, OPT_BRIEF, OPT_CURSOR,
    OPT_ALERT, OPT_CONFIRM, OPT_SHAKE, OPT_FLASH,
    OPT_MASTER, OPT_MUSIC, OPT_FX, OPT_CRY, OPT_STEREO, OPT_BEEP, OPT_SONG,
    OPT_THEME, OPT_FRAME, OPT_TRANSITION, OPT_HINT, OPT_RESET, OPT_COUNT
};

enum { SETTINGS_FIELD, SETTINGS_TITLE, SETTINGS_BREAK };
extern u8 gEbtOptions[OPT_COUNT];
#define PREF(key) (gEbtOptions[OPT_##key])
extern u8 gEbtGain[3];
void EbtLoadOptions(bool8 existing);
void EbtApplyOptions(void);
void EbtSetLanguage(u8 lang);
bool8 EbtSyncLanguage(void);
bool8 EbtOptionsSector(const u8 *data);
void EbtShowSettings(u8 origin);
bool8 EbtSettingsInput(void);
void EbtSettingsDraw(void);
void EbtSettingsTick(void);
bool8 EbtSettingsKey(void);
void EbtDrawProfile(void);
void EbtApplyTheme(u16 offset);
const u8 *EbtSortLabel(u8 index);
u16 EbtMusicChoice(u16 original, bool8 preview);
void EbtRefreshMix(void);
s8 EbtFadeDelay(void);

#endif
