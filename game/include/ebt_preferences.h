#ifndef GUARD_EBT_PREFERENCES_H
#define GUARD_EBT_PREFERENCES_H
#include "ebt_settings.h"
extern const u8 gEbtLimits[OPT_COUNT];
void EbtPreset(u8 profile);
u8 EbtPresetId(void);
void EbtResetOptions(void);
bool8 EbtSaveOptions(void);
#endif
