#ifndef GUARD_EBT_ARCHIVE_H
#define GUARD_EBT_ARCHIVE_H

#include "ebt_event.h"

#define EBT_MODEL_NAME 10
#define EBT_EVENTS 20
#define EBT_CUP_COUNT 10
#define EBT_LEAGUE 18
#define EBT_FINAL 19
#define EBT_NO_EVENT 255

enum EbtBookStat
{
    STAT_EBT_WINS, STAT_EBT_LOSSES, STAT_EBT_DRAWS, STAT_EBT_QUITS,
    STAT_EBT_PERFECT, STAT_EBT_TURNS, STAT_EBT_RETRIES, STAT_EBT_STARTS
};

struct EbtRecord
{
    u16 attempts, titles, fastest;
    u8 bestRound, bestPerfect;
};

struct EbtStage
{
    u16 first[2];
    u8 mode, rule, division, rounds;
};

extern const struct EbtStage gEbtStages[EBT_EVENTS];
u8 EbtStageId(u8 mode, u8 rule, u8 division);
u16 EbtMatchId(const struct EbtRun *run);
void EbtRecordEntry(void);
void EbtRecordResult(void);
void EbtRecordRetry(void);
void EbtRecordTitle(void);
struct EbtRecord EbtGetRecord(u8 route, u8 event);
u32 EbtStat(u8 route, u8 stat);
bool8 EbtCleared(u8 route, u8 event);
bool8 EbtUnlocked(u8 route, u8 event);
u8 EbtTrophyCount(u8 route);
void EbtPause(void);
void EbtUnpause(void);
bool8 EbtRestore(void);
const u8 *EbtModelName(u8 rule, u8 pos);
bool8 EbtReadModel(u8 rule, u8 pos, struct EbtRoster *group);
void EbtWriteModel(u8 rule, u8 pos, const u8 *name, const struct EbtRoster *group);
void EbtEraseModel(u8 rule, u8 pos);
struct EbtGate
{
    u16 rival;
    u8 mode, division, arena, difficulty, cursor, record, route, newTitle;
};
extern struct EbtGate gEbtGate;
#define GATE gEbtGate
u8 EbtGateKey(void);
u8 EbtGateHome(void);
const u8 *EbtStageName(void);
void UiGateDraw(void);
void UiGateInput(void);
void UiRegister(void);
void UiTourDraw(void);
void UiTourInput(void);
void UiEndStory(void);
void UiEndingDraw(void);
void UiEndingInput(void);
void UiOrb(u8 x, u8 y, bool8 night);
void UiFang(u8 x, u8 y, bool8 night);
u16 EbtTourMusic(bool8 battle);
const u8 *EbtPrizeLabel(void);
void EbtOpenTower(void);
void EbtOpenFang(void);
void UiModelOpen(void);
void UiModelDraw(void);
void UiModelInput(void);
#endif
