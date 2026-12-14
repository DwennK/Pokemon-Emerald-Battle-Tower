#include "global.h"
#include "ebt_coast.h"
#include "ebt_archive.h"
#include "constants/characters.h"
#include "pokemon_storage_system.h"

// The last 1,968 bytes of storage sector 13. No ABI padding or pointers on disk.
enum
{
    A_CRC = 0, A_MAGIC = 4, A_COUNTER = 8, A_VERSION = 12, A_TABLES = 13,
    A_ROUTE = 16, A_SPEED = 17, A_LAND = 18, A_RESUME = 32, A_STATS = 96, A_RECORDS = 160,
    A_TEAMS = 528, MODEL_BYTES = 36, RECORD_BYTES = 8
};
#define ARCHIVE (gPokemonStoragePtr->ebtData)
#define ARCHIVE_MAGIC 0x32544241
typedef char archive_end[(A_TEAMS + EBT_RULES * EBT_MODELS * MODEL_BYTES == EBT_ARCHIVE_BYTES
                    && sizeof(ARCHIVE) == EBT_ARCHIVE_BYTES) ? 1 : -1];

static u16 Get16(const u8 *p)
{
    return p[0] | (p[1] << 8);
}

static u32 Get32(const u8 *p)
{
    return Get16(p) | ((u32)Get16(p + 2) << 16);
}

static void Put16(u8 *p, u16 n)
{
    p[0] = n;
    p[1] = n >> 8;
}

static void Put32(u8 *p, u32 n)
{
    Put16(p, n);
    Put16(p + 2, n >> 16);
}

static u32 Digest(const u8 *p)
{
    u32 crc = 0xffffffff;
    u16 i;
    u8 j;
    for (i = 4; i < EBT_ARCHIVE_BYTES; i++)
    {
        crc ^= p[i];
        for (j = 0; j < 8; j++)
            crc = (crc >> 1) ^ ((crc & 1) ? 0xedb88320 : 0);
    }
    return ~crc;
}

bool8 EbtOldCoast(void)
{
    return ARCHIVE[A_LAND] == 0;
}

void EbtSealArchive(u32 generation)
{
    ARCHIVE[A_LAND] = 1;
    Put32(ARCHIVE + A_COUNTER, generation);
    Put32(ARCHIVE + A_CRC, Digest(ARCHIVE));
}

void EbtNewArchive(void)
{
    memset(ARCHIVE, 0, EBT_ARCHIVE_BYTES);
    Put32(ARCHIVE + A_MAGIC, ARCHIVE_MAGIC);
    ARCHIVE[A_VERSION] = EBT_VERSION;
    Put16(ARCHIVE + A_TABLES, EBT_DATA_VERSION);
    ARCHIVE[A_SPEED] = 1;
}

u8 EbtSpeed(void) { return ARCHIVE[A_SPEED]; }
u8 EbtRoute(void) { return ARCHIVE[A_ROUTE]; }
void EbtSetSpeed(u8 speed) { if (speed >= 1 && speed <= 4) ARCHIVE[A_SPEED] = speed; }
void EbtSetRoute(u8 route) { if (!route || (route == 1 && EbtCleared(0, EBT_FINAL))) ARCHIVE[A_ROUTE] = route; }

static void ReadGroup(const u8 *p, struct EbtRoster *group)
{
    u8 i;
    for (i = 0; i < EBT_ROSTER; i++, p += 4)
    {
        group->slots[i].setId = Get16(p);
        group->slots[i].itemId = Get16(p+2);
    }
}

static void WriteGroup(u8 *p, const struct EbtRoster *group)
{
    u8 i;
    for (i = 0; i < EBT_ROSTER; i++, p += 4)
    {
        Put16(p, group->slots[i].setId);
        Put16(p+2, group->slots[i].itemId);
    }
}

static u16 ModelOffset(u8 rule, u8 pos)
{
    return A_TEAMS + MODEL_BYTES * ((rule - 1) * EBT_MODELS + pos);
}

const u8 *EbtModelName(u8 rule, u8 pos)
{
    const u8 *p;
    if (!EbtFindRule(rule) || pos >= EBT_MODELS)
        return NULL;
    p = ARCHIVE + ModelOffset(rule, pos);
    return p[0] == rule ? p+1 : NULL;
}

bool8 EbtReadModel(u8 rule, u8 pos, struct EbtRoster *group)
{
    struct EbtRoster copy;
    if (!EbtModelName(rule, pos))
        return FALSE;
    ReadGroup(ARCHIVE + ModelOffset(rule,pos) + 12, &copy);
    if (EbtCheckGroup(&copy, rule, TRUE))
        return FALSE;
    *group = copy;
    return TRUE;
}

void EbtWriteModel(u8 rule, u8 pos, const u8 *name, const struct EbtRoster *group)
{
    u8 *p;
    if (pos >= EBT_MODELS || EbtCheckGroup(group, rule, TRUE) || name[0] == EOS || name[EBT_MODEL_NAME] != EOS)
        return;
    p = ARCHIVE + ModelOffset(rule,pos);
    p[0] = rule;
    memcpy(p+1, name, EBT_MODEL_NAME+1);
    WriteGroup(p+12, group);
}

void EbtEraseModel(u8 rule, u8 pos)
{
    if (EbtModelName(rule, pos))
        memset(ARCHIVE + ModelOffset(rule,pos), 0, MODEL_BYTES);
}

static u16 RecordOffset(u8 route, u8 event)
{
    return A_RECORDS + (route * EBT_EVENTS + event) * RECORD_BYTES;
}

struct EbtRecord EbtGetRecord(u8 route, u8 event)
{
    struct EbtRecord rec = {0};
    if (route <= 1 && event < EBT_EVENTS)
    {
        const u8 *p = ARCHIVE + RecordOffset(route,event);
        rec.attempts = Get16(p);
        rec.titles = Get16(p+2);
        rec.fastest = Get16(p+4);
        rec.bestRound = p[6];
        rec.bestPerfect = p[7];
    }
    return rec;
}

bool8 EbtCleared(u8 route, u8 event)
{
    return route <= 1 && event < EBT_EVENTS && Get16(ARCHIVE + RecordOffset(route,event) + 2);
}

u8 EbtTrophyCount(u8 route)
{
    u8 i, count = 0;
    for (i = 0; i < EBT_EVENTS; i++)
        if (EbtCleared(route, i))
            count++;
    return count;
}

u32 EbtStat(u8 route, u8 stat)
{
    if (route > 1 || stat > STAT_EBT_STARTS)
        return 0;
    return Get32(ARCHIVE + A_STATS + route*32 + stat*4);
}

static void AddStat(u8 stat, u16 value)
{
    u8 *p = ARCHIVE + A_STATS + RUN.route*32 + stat*4;
    u32 n = Get32(p) + value;
    Put32(p, n < value ? 0xffffffff : n);
}

static u8 *ActiveRecord(void)
{
    u8 i = EbtStageId(RUN.mode, RUN.ruleId, RUN.division);
    if (i == EBT_NO_EVENT || RUN.route > 1)
        return NULL;
    return ARCHIVE + RecordOffset(RUN.route, i);
}

void EbtRecordEntry(void)
{
    u8 *p = ActiveRecord();
    if (!p)
        return;
    if (Get16(p) != 0xffff)
        Put16(p, Get16(p)+1);
    AddStat(STAT_EBT_STARTS, 1);
}

void EbtRecordResult(void)
{
    u8 *p = ActiveRecord();
    u32 turns;
    if (!p)
        return;
    AddStat(SERIES.result.outcome - EBT_WIN, 1);
    AddStat(STAT_EBT_TURNS, SERIES.result.turns);
    turns = SERIES.totalTurns + SERIES.result.turns;
    SERIES.totalTurns = min(turns, 65535);
    if (SERIES.result.outcome == EBT_WIN && !SERIES.result.playerFaints)
    {
        SERIES.flawless++;
        AddStat(STAT_EBT_PERFECT, 1);
    }
    p[6] = max(p[6], RUN.round);
    p[7] = max(p[7], SERIES.flawless);
}

void EbtRecordRetry(void)
{
    if (RUN.mode == EBT_CUP && SERIES.result.outcome != EBT_DRAW)
        AddStat(STAT_EBT_RETRIES, 1);
}

void EbtRecordTitle(void)
{
    u8 *p = ActiveRecord();
    if (!p)
        return;
    if (Get16(p+2) != 0xffff)
        Put16(p+2, Get16(p+2)+1);
    if (!Get16(p+4) || Get16(p+4) > SERIES.totalTurns)
        Put16(p+4, SERIES.totalTurns);
}

bool8 EbtSuspended(void)
{
    return ARCHIVE[A_RESUME] == 1;
}

void EbtUnpause(void)
{
    memset(ARCHIVE + A_RESUME, 0, A_STATS - A_RESUME);
}

void EbtPause(void)
{
    u8 *p = ARCHIVE + A_RESUME;
    EbtUnpause();
    if (RUN.mode == EBT_FREE || RUN.phase != EBT_PREVIEW || RUN.opponentId != EbtMatchId(&RUN))
        return;
    p[0] = 1;
    p[1] = RUN.mode;
    p[2] = RUN.route;
    p[3] = RUN.ruleId;
    p[4] = RUN.division;
    p[5] = RUN.round;
    p[6] = RUN.retries;
    p[7] = SERIES.flawless;
    Put16(p+8, RUN.opponentId);
    Put16(p+10, SERIES.totalTurns);
    Put32(p+12, RUN.encounterId);
    WriteGroup(p+16, &RUN.locked);
    memcpy(p+40, SERIES.cpu.indices, EBT_ACTIVE);
}

static bool8 ReadPause(const u8 *p, struct EbtRun *run)
{
    const struct EbtRival *rival;
    struct EbtOrder cpu;
    run->mode = p[1];
    run->route = p[2];
    run->ruleId = p[3];
    run->division = p[4];
    run->round = p[5];
    run->retries = p[6];
    run->opponentId = Get16(p+8);
    run->encounterId = Get32(p+12);
    run->phase = EBT_PREVIEW;
    run->dataVersion = EBT_DATA_VERSION;
    ReadGroup(p+16, &run->locked);
    memcpy(cpu.indices, p+40, EBT_ACTIVE);
    rival = EbtRival(run->opponentId);
    return p[0] == 1 && rival && rival->rule == run->ruleId
        && run->opponentId == EbtMatchId(run) && p[7] <= run->round
        && run->retries <= (run->mode == EBT_CUP ? p[7] : 0)
        && run->encounterId >= run->round && run->encounterId != 0xffffffff
        && !EbtCheckGroup(&run->locked, run->ruleId, TRUE)
        && EbtOrderValid(&rival->party, run->ruleId, &cpu);
}

bool8 EbtRestore(void)
{
    const u8 *p = ARCHIVE + A_RESUME;
    u8 id;
    memset(&SERIES, 0, sizeof(SERIES));
    if (!ReadPause(p, &RUN))
        return FALSE;
    id = EbtStageId(RUN.mode, RUN.ruleId, RUN.division);
    if (!EbtUnlocked(RUN.route, id))
        return FALSE;
    SERIES.length = gEbtStages[id].rounds;
    SERIES.flawless = p[7];
    SERIES.totalTurns = Get16(p+10);
    SERIES.skill = EbtCurrentRival()->skill;
    SERIES.arena = EbtCurrentRival()->arena;
    if (!EbtPrepareMatch() || SERIES.cpu.indices[0] != p[40]
     || SERIES.cpu.indices[1] != p[41] || SERIES.cpu.indices[2] != p[42])
        return FALSE;
    EbtUnpause();
    return TRUE;
}

bool8 EbtArchiveCompatible(const u8 *data)
{
    // A readable but unsupported format must never be treated as a torn write.
    return Get32(data+A_MAGIC) == ARCHIVE_MAGIC && data[A_VERSION] == EBT_VERSION
        && Get16(data+A_TABLES) == EBT_DATA_VERSION && data[A_LAND] <= 1;
}

static bool8 CheckModel(const u8 *p, u8 rule)
{
    u8 i;
    struct EbtRoster group;
    if (!p[0])
        return TRUE;
    if (p[0] != rule || p[1] == EOS || p[11] != EOS)
        return FALSE;
    for (i = 1; i < 11 && p[i] != EOS; i++)
    {
        u8 c = p[i];
        if (!((c >= CHAR_A && c <= CHAR_z) || (c >= CHAR_0 && c <= CHAR_9)
            || c == CHAR_E_ACUTE || c == CHAR_E_GRAVE || c == CHAR_A_GRAVE || c == CHAR_C_CEDILLA
            || c == CHAR_e_ACUTE || c == CHAR_e_GRAVE || c == CHAR_a_GRAVE || c == CHAR_c_CEDILLA))
            return FALSE;
    }
    ReadGroup(p+12, &group);
    return !EbtCheckGroup(&group, rule, TRUE);
}

bool8 EbtArchiveValid(const u8 *data, u32 generation)
{
    struct EbtRun tmp;
    u8 i, j;
    if (!EbtArchiveCompatible(data) || Get32(data+A_COUNTER) != generation
     || Get32(data+A_CRC) != Digest(data) || data[A_SPEED] < 1 || data[A_SPEED] > 4
     || data[A_ROUTE] > 1 || (data[A_ROUTE] && !Get16(data+RecordOffset(0,EBT_FINAL)+2)))
        return FALSE;
    for (i = 1; i <= EBT_RULES; i++)
        for (j = 0; j < EBT_MODELS; j++)
            if (!CheckModel(data+ModelOffset(i,j), i))
                return FALSE;
    for (i = 0; i < 2; i++)
        for (j = 0; j < EBT_EVENTS; j++)
        {
            const u8 *p = data+RecordOffset(i,j);
            if (Get16(p+2) > Get16(p) || p[7] > p[6] || p[6] > gEbtStages[j].rounds
             || (Get16(p+2) && p[6] != gEbtStages[j].rounds))
                return FALSE;
        }
    if (!data[A_RESUME])
        return TRUE;
    if (!ReadPause(data+A_RESUME, &tmp) || tmp.route != data[A_ROUTE])
        return FALSE;
    i = EbtStageId(tmp.mode, tmp.ruleId, tmp.division);
    return i != EBT_NO_EVENT && Get16(data+RecordOffset(tmp.route,i));
}
