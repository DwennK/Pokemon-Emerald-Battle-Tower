#ifndef GUARD_EBT_UI_H
#define GUARD_EBT_UI_H

#include "ebt_game.h"
#include "main.h"
#include "string_util.h"
#include "text.h"
#include "sound.h"
#include "constants/songs.h"

enum EbtScene {
    ST_LIST, ST_FILTER, ST_CARD, ST_ROSTER, ST_ACTION, ST_EQUIP,
    ST_REPLACE, ST_SHIFT, ST_CONFIRM, ST_READY, ST_NOTE,
    ST_CUP, ST_BRIEF, ST_PREVIEW, ST_VS, ST_RESULT, ST_RETRY, ST_AWARD,
    ST_FINISH, ST_MATCH_ERROR, ST_WRITE, ST_SUSPENDED,
    ST_MODELS, ST_MODEL_ACTION, ST_MODEL_VIEW, ST_MODEL_NAME,
    ST_FREE, ST_RECORDS, ST_STATS, ST_RULES,
    ST_TOWER, ST_FANG, ST_ROUTE, ST_ENDING, ST_SETTINGS, ST_PROFILE, ST_MAP
};

enum EbtInk {
    I_CLEAR, I_INK, I_DARK, I_ROW, I_CYAN, I_TEAL, I_MINT, I_ICE,
    I_SAND, I_GOLD, I_WHITE, I_BLUE, I_BAY, I_RED, I_SHADE, I_GRAY
};

struct EbtDesk {
    u8 scene, rule, slot, cursor, move, page, gear, from;
    u8 filter, sort, showAll, pick, old, target, step, held;
    u16 pos, count, number, viewed, notice;
    u8 back, parent, question, start, exit;
    u16 list[EBT_DEX];
    u8 destination, fromMap;
};

extern struct EbtDesk gEbtDesk;
extern struct EbtRoster gEbtDrafts[EBT_RULES];
#define UI gEbtDesk
#define GROUP (gEbtDrafts[UI.rule - 1])
#define SLOT(i) (GROUP.slots[(i)])
#define MEMBER(i) EbtGetSet(SLOT(i).setId)
#define KEY(k) (JOY_NEW(k) != 0)

enum EbtPoster {
    POSTER_CUP = 0, POSTER_BRIEF = 4, POSTER_VS = 8,
    POSTER_PRIZE, POSTER_MOON, POSTER_RETRY, POSTER_NONE
};

void EbtOpenMap(void);
void UiMapDraw(void);
void UiMapInput(void);
void UiMapPulse(void);
void UiMapReset(void);
void UiPoster(u8 poster);
void UiOpen(u8 scene);
void UiExit(void);
void UiSave(u8 back);
void UiRedraw(void);
void UiScene(u8 scene);
void UiNote(u16 text, u8 back);
void UiAsk(u16 text, u8 back);
void UiBox(u8 x, u8 y, u8 w, u8 h, u8 color);
void UiPrint(u8 x, u8 y, u8 color, const u8 *str);
void UiBold(u8 x, u8 y, u8 color, const u8 *str);
void UiRight(u8 x, u8 y, u8 color, const u8 *str);
void UiCenter(u8 x, u8 y, u8 color, const u8 *str);
void UiFit(u8 x, u8 y, u8 w, u8 color, const u8 *str);
void UiNumber(u8 x, u8 y, u8 color, u32 number);
void UiRatio(u8 x, u8 y, u8 color, u16 left, u16 right);
void UiFooter(const u8 *hint);
void UiBegin(const u8 *title, const u8 *right, const u8 *hint);
void UiCard(u8 x, u8 y, u8 w, u8 h, u8 color);
void UiOption(u8 x, u8 y, u8 w, bool8 active, const u8 *str);
void UiMon(u16 species, u32 pid, u8 x, u8 y);
void UiIcon(const struct EbtSet *set, u8 x, u8 y, bool8 selected);
void UiTypes(u16 species, u8 x, u8 y, u8 width, u8 color);
void UiRibbon(u8 pos);
u8 UiNext(u8 pos, s16 delta, u8 count);
s8 UiVertical(void);
s8 UiHorizontal(void);
s8 UiShoulders(void);
void UiError(u8 check);
void UiBeep(void);
void UiRentalDraw(void);
void UiRentalInput(void);
void UiList(u16 number);
void UiReady(void);

#endif
