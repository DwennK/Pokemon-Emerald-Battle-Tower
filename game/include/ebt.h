#ifndef GUARD_EBT_H
#define GUARD_EBT_H

// A versioned profile marker in the eight reserved bytes of SaveBlock2.
#define EBT_MAGIC 0x32544245
#define EBT_VERSION 2
#define EBT_ARCHIVE_BYTES 1968
#define EBT_DATA_VERSION 1
#define EBT_LANGUAGE (gSaveBlock2Ptr->filler_90[5])

extern const u8 Ebt_EventScript_Map[];
extern const u8 Ebt_EventScript_Menu[];
extern const u8 Ebt_EventScript_Rental[];
void EbtResetDrafts(void);
void CB2_EbtBoot(void);
u16 EbtLanguage(void);
void EbtOpenMenu(void);
void EbtOpenRoute(void);
void EbtIslandLight(u16 offset, u16 count);
u8 EbtCheckFlash(void);
bool8 EbtLoadChecked(void);
bool8 EbtGenerationIs(u32 generation);
bool8 EbtRecovered(void);
bool8 EbtSaveProfile(void);
bool8 EbtOverwritesProfile(void);
void EbtNewArchive(void);
bool8 EbtArchiveValid(const u8 *data, u32 generation);
bool8 EbtArchiveCompatible(const u8 *data);
void EbtSealArchive(u32 generation);
bool8 EbtSuspended(void);
extern const u8 Ebt_EventScript_Resume[];
u8 EbtRoute(void);
u8 EbtSpeed(void);
void EbtSetSpeed(u8 speed);
void EbtSetRoute(u8 route);
void EbtSetProfile(u8 language);
#endif
