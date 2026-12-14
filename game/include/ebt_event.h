#ifndef GUARD_EBT_EVENT_H
#define GUARD_EBT_EVENT_H
#include "ebt_game.h"
#include "ebt/strategy.h"
#include "ebt/battle_bridge.h"

struct EbtRival
{
    u16 id;
    u8 rule, look, style, skill, arena, name[8];
    struct EbtRoster party;
    u8 intro[2][41], loss[2][41], win[2][41];
};

struct EbtSeries
{
    struct EbtRun run;
    struct EbtOrder player, cpu;
    u8 count, side, row, skill, arena, length, active, perfect;
    struct EbtBattleResult result;
    struct EbtPublicTeam playerView, rivalView;
    u16 totalTurns;
    u8 flawless;
};

extern struct EbtSeries gEbtSeries;
#define SERIES gEbtSeries
#define RUN (gEbtSeries.run)
const struct EbtRival *EbtRival(u16 id);
u16 EbtRivalCount(void);
const struct EbtRival *EbtCurrentRival(void);
bool8 EbtInBattle(void);
u8 EbtTempo(void);
u8 EbtRivalClass(void);
const u8 *EbtRivalName(void);
const u8 *EbtRivalSpeech(u8 which);
bool8 EbtPrepareMatch(void);
void EbtLaunchBattle(void);
void EbtAfterBattle(void);
void EbtStartThinking(void);
u8 EbtOpponentMove(u8 battler);
u8 EbtOpponentSwitch(u8 battler, bool8 forced);
void EbtOpenCups(void);
void EbtOpenFree(void);
void EbtOpenRecords(void);
u8 EbtEnvironment(void);
u8 EbtBattleScene(void);
void EbtLoadArena(void);
void EbtAnimateArena(void);
void UiEventDraw(void);
void UiEventInput(void);
void UiBeginRun(void);
void UiEventHome(void);
void UiBattle(void);
void UiResume(u8 scene);
void UiTrainer(u8 facilityClass, u8 x, u8 y);
void UiTrophy(u8 x, u8 y, u8 kind);
void UiAward(void);
#endif
