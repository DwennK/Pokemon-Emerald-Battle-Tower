#ifndef GUARD_EBT_COAST_H
#define GUARD_EBT_COAST_H

#define EBT_LANDING_X 47
#define EBT_LANDING_Y 39
#define EBT_EAST_LANDING_X 18
#define EBT_EAST_LANDING_Y 19

bool8 EbtOnCoast(void);
bool8 EbtOldCoast(void);
void EbtResetCoast(void);
bool8 EbtCoastBlock(int x, int y, u16 *tiles);
void EbtAnimateCoast(void (*queue)(const u16 *, u16 *, u16));
void EbtCoastMusic(void);
u16 EbtSupport(void);

#endif
