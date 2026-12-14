#include "global.h"
#include "ebt_event.h"
#include "ebt_ui.h"
#include "ebt_archive.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "constants/battle_frontier.h"
#include "constants/frontier_util.h"
#include "constants/moves.h"
#include "constants/map_types.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/trainers.h"
#include "overworld.h"
#include "pokemon.h"
#include "../data/ebt/encounters.h"

EWRAM_DATA struct EbtSeries gEbtSeries = {0};
EWRAM_DATA static struct EbtChoices sDecision = {0};
EWRAM_DATA static struct EbtBattleRequest sRequest = {0};

u16 EbtRivalCount(void)
{
    return ARRAY_COUNT(sRivals)-1;
}

const struct EbtRival *EbtRival(u16 id)
{
    if (!id || id >= ARRAY_COUNT(sRivals) || sRivals[id].id != id)
        return NULL;
    return &sRivals[id];
}

const struct EbtRival *EbtCurrentRival(void)
{
    return EbtRival(RUN.opponentId);
}

bool8 EbtInBattle(void)
{
    return SERIES.active && RUN.phase == EBT_BATTLE;
}

// Only consumers of presentation time use this multiplier. Frame scheduling,
// the controller, the mixer and the battle script interpreter run once.
u8 EbtTempo(void)
{
    return EbtInBattle() ? EbtSpeed() : 1;
}

u8 EbtRivalClass(void)
{
    return EbtCurrentRival()->look;
}

const u8 *EbtRivalName(void)
{
    return EbtCurrentRival()->name;
}

const u8 *EbtRivalSpeech(u8 which)
{
    const struct EbtRival *rival = EbtCurrentRival();
    if (which == FRONTIER_BEFORE_TEXT)
        return rival->intro[EBT_LANGUAGE];
    if (which == FRONTIER_PLAYER_WON_TEXT)
        return rival->loss[EBT_LANGUAGE];
    return rival->win[EBT_LANGUAGE];
}

static void DescribeSpecies(struct EbtProfile *p, u16 species)
{
    const struct SpeciesInfo *data = &gSpeciesInfo[species];
    p->ability = !data->abilities[1] || data->abilities[0] == data->abilities[1]
        ? data->abilities[0] : ABILITY_NONE;
    p->physical = data->baseAttack;
    p->special = data->baseSpAttack;
    p->bulk = (data->baseHP * 2 + data->baseDefense + data->baseSpDefense) / 4;
    p->pace = data->baseSpeed;
}

static u16 MoveRole(u16 move)
{
    switch (move)
    {
    case MOVE_SUNNY_DAY: return EBT_DRY;
    case MOVE_RAIN_DANCE: return EBT_WET;
    case MOVE_BATON_PASS: return EBT_PASS;
    case MOVE_SPIKES: return EBT_HAZARD;
    case MOVE_RECOVER:
    case MOVE_SOFT_BOILED:
    case MOVE_WISH:
    case MOVE_MILK_DRINK:
    case MOVE_REST:
    case MOVE_SYNTHESIS:
    case MOVE_MOONLIGHT: return EBT_HEAL;
    case MOVE_THUNDER_WAVE:
    case MOVE_STUN_SPORE:
    case MOVE_AGILITY:
    case MOVE_DRAGON_DANCE: return EBT_SPEED_CONTROL;
    case MOVE_EXPLOSION:
    case MOVE_SELF_DESTRUCT: return EBT_BOOM;
    case MOVE_ROAR:
    case MOVE_WHIRLWIND: return EBT_PHAZE;
    case MOVE_SLEEP_POWDER:
    case MOVE_YAWN:
    case MOVE_HYPNOSIS:
    case MOVE_SPORE: return EBT_SLEEP;
    case MOVE_COUNTER:
    case MOVE_MIRROR_COAT:
    case MOVE_ENCORE: return EBT_TRAP;
    case MOVE_ICE_BEAM:
    case MOVE_ICE_PUNCH: return EBT_COLD;
    case MOVE_BRICK_BREAK:
    case MOVE_FOCUS_PUNCH:
    case MOVE_TRICK: return EBT_WALLBREAK;
    default: return 0;
    }
}

bool8 EbtPrepareMatch(void)
{
    const struct EbtRival *rival = EbtCurrentRival();
    u8 i, j;
    if (!rival || rival->rule != RUN.ruleId || EbtCheckGroup(&RUN.locked, RUN.ruleId, TRUE)
        || EbtCheckGroup(&rival->party, RUN.ruleId, TRUE))
        return FALSE;
    EbtVisible(&RUN.locked, &SERIES.playerView);
    EbtVisible(&rival->party, &SERIES.rivalView);
    memset(&sDecision, 0, sizeof(sDecision));
    sDecision.own = SERIES.rivalView;
    sDecision.style = rival->style;
    sDecision.cap = EbtFindRule(RUN.ruleId)->levelSumLimit;
    sDecision.skill = SERIES.skill;
    sDecision.night = RUN.mode != EBT_FREE && RUN.route;
    for (i = 0; i < EBT_ROSTER; i++)
    {
        const struct EbtSet *mon = EbtGetSet(rival->party.slots[i].setId);
        struct EbtCoverage *options = &sDecision.options[i];
        u8 ability = GetAbilityBySpecies(mon->speciesId,mon->abilitySlot);
        DescribeSpecies(&sDecision.publicFoe[i], SERIES.playerView.members[i].speciesId);
        DescribeSpecies(&options->self, mon->speciesId);
        options->self.ability = ability;
        options->speed = options->self.pace;
        if (ability == ABILITY_SWIFT_SWIM)
            options->traits |= EBT_SWIM;
        if (ability == ABILITY_CHLOROPHYLL)
            options->traits |= EBT_GROW;
        if (ability == ABILITY_DRIZZLE)
            options->traits |= EBT_WET | EBT_AUTO;
        if (ability == ABILITY_DROUGHT)
            options->traits |= EBT_DRY | EBT_AUTO;
        if (ability == ABILITY_MAGNET_PULL || ability == ABILITY_ARENA_TRAP || ability == ABILITY_SHADOW_TAG)
            options->traits |= EBT_TRAP;
        if (options->self.physical >= 95 || options->self.special >= 95)
            options->traits |= EBT_RECEIVE;
        for (j = 0; j < MAX_MON_MOVES; j++)
        {
            u16 move = mon->moves[j];
            if (move == MOVE_NONE)
                continue;
            options->power[j] = min(EbtMovePower(mon, move), 120);
            options->types[j] = EbtMoveType(mon, move);
            options->traits |= MoveRole(move);
            if (move == MOVE_DOUBLE_KICK || move == MOVE_BONEMERANG || move == MOVE_TWINEEDLE)
                options->power[j] *= 2;
            if (move == MOVE_COUNTER || move == MOVE_MIRROR_COAT || move == MOVE_SEISMIC_TOSS
             || move == MOVE_NIGHT_SHADE || move == MOVE_REVERSAL)
                options->power[j] = 65;
            if (move == MOVE_SELF_DESTRUCT || move == MOVE_EXPLOSION)
                options->power[j] = 73;
            if (move == MOVE_SPIKES || move == MOVE_FAKE_OUT || move == MOVE_SLEEP_POWDER
              || move == MOVE_THUNDER_WAVE || move == MOVE_SPORE
              || (rival->style == EBT_RAIN && move == MOVE_RAIN_DANCE)
              || (rival->style == EBT_SUN && move == MOVE_SUNNY_DAY))
                options->support++;
        }
    }
    memset(&SERIES.player, 0, sizeof(SERIES.player));
    SERIES.side = SERIES.row = SERIES.count = 0;
    RUN.phase = EBT_PREVIEW;
    return EbtDecideOrder(&sDecision, &SERIES.playerView, &SERIES.cpu)
        && EbtOrderValid(&rival->party, RUN.ruleId, &SERIES.cpu);
}

static void ClearTeams(void)
{
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    gPlayerPartyCount = gEnemyPartyCount = 0;
}

static void CB2_AfterMatch(void)
{
    u8 outcome = gBattleOutcome & ~B_OUTCOME_LINK_BATTLE_RAN;
    if (!EbtInBattle() || sRequest.encounterId != RUN.encounterId)
    {
        ClearTeams();
        SERIES.active = FALSE;
        UiResume(ST_MATCH_ERROR);
        return;
    }
    SERIES.result.encounterId = sRequest.encounterId;
    SERIES.result.playerFaints = gBattleResults.playerFaintCounter;
    SERIES.result.turns = gBattleResults.battleTurnCounter;
    if (outcome == B_OUTCOME_WON || outcome == B_OUTCOME_LOST || outcome == B_OUTCOME_DREW)
        SERIES.result.turns++;
    switch (outcome)
    {
    case B_OUTCOME_WON: SERIES.result.outcome = EBT_WIN; break;
    case B_OUTCOME_LOST: SERIES.result.outcome = EBT_LOSS; break;
    case B_OUTCOME_DREW: SERIES.result.outcome = EBT_DRAW; break;
    case B_OUTCOME_FORFEITED:
    case B_OUTCOME_RAN: SERIES.result.outcome = EBT_FORFEIT; break;
    default: SERIES.result.outcome = EBT_INVALID; break;
    }
    ClearTeams();
    SERIES.active = FALSE;
    gBattleTypeFlags = 0;
    gTrainerBattleOpponent_A = 0;
    gBattleOutcome = 0;
    SetMainCallback1(NULL);
    EbtAfterBattle();
}

void EbtLaunchBattle(void)
{
    const struct EbtRival *rival = EbtCurrentRival();
    u8 i;
    ClearTeams();
    if (!rival || RUN.phase != EBT_PREVIEW || SERIES.count != EBT_ACTIVE
        || !EbtOrderValid(&RUN.locked, RUN.ruleId, &SERIES.player)
        || !EbtOrderValid(&rival->party, RUN.ruleId, &SERIES.cpu))
    {
        UiResume(ST_MATCH_ERROR);
        return;
    }
    sRequest.encounterId = ++RUN.encounterId;
    sRequest.ruleId = RUN.ruleId;
    sRequest.opponentId = RUN.opponentId;
    sRequest.arenaId = SERIES.arena;
    sRequest.dataVersion = RUN.dataVersion;
    sRequest.aiProfile = SERIES.skill;
    for (i = 0; i < EBT_ACTIVE; i++)
    {
        struct EbtSlot a = RUN.locked.slots[SERIES.player.indices[i]];
        struct EbtSlot b = rival->party.slots[SERIES.cpu.indices[i]];
        sRequest.player[i] = a;
        sRequest.opponent[i] = b;
        if (!EbtCreateMon(&gPlayerParty[i], a.setId, a.itemId)
         || !EbtCreateMon(&gEnemyParty[i], b.setId, b.itemId))
        {
            ClearTeams();
            UiResume(ST_MATCH_ERROR);
            return;
        }
    }
    EbtStartThinking();
    CalculatePlayerPartyCount();
    CalculateEnemyPartyCount();
    RUN.phase = EBT_BATTLE;
    SERIES.active = TRUE;
    gTrainerBattleOpponent_A = 1; // Bounded engine ID. The presentation hooks own the identity.
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_BATTLE_TOWER;
    gBattleScripting.specialTrainerBattleType = SPECIAL_BATTLE_TOWER;
    gBattleOutcome = 0;
    gMain.savedCallback = CB2_AfterMatch;
    PlayMapChosenOrBattleBGM(EbtTourMusic(TRUE));
    SetMainCallback2(CB2_InitBattle);
}

// For moves such as Nature Power the mechanical terrain matches the backdrop.
u8 EbtEnvironment(void)
{
    static const u8 terrain[] =
    {
        BATTLE_ENVIRONMENT_BUILDING, BATTLE_ENVIRONMENT_WATER,
        BATTLE_ENVIRONMENT_GRASS, BATTLE_ENVIRONMENT_SAND,
        BATTLE_ENVIRONMENT_MOUNTAIN, BATTLE_ENVIRONMENT_CAVE,
        BATTLE_ENVIRONMENT_POND, BATTLE_ENVIRONMENT_LONG_GRASS,
        BATTLE_ENVIRONMENT_UNDERWATER, BATTLE_ENVIRONMENT_BUILDING
    };
    return SERIES.arena < ARRAY_COUNT(terrain) ? terrain[SERIES.arena] : BATTLE_ENVIRONMENT_BUILDING;
}

u8 EbtBattleScene(void)
{
    static const u8 venues[] = {MAP_BATTLE_SCENE_AQUA, MAP_BATTLE_SCENE_GLACIA,
                                 MAP_BATTLE_SCENE_PHOEBE, MAP_BATTLE_SCENE_DRAKE};
    if (!EbtInBattle())
        return GetCurrentMapBattleScene();
    if (RUN.mode == EBT_CHAMPIONS && RUN.division == 9)
        return RUN.route ? MAP_BATTLE_SCENE_PHOEBE : MAP_BATTLE_SCENE_MAGMA;
    if (!SERIES.arena)
        return venues[(RUN.ruleId - 1 + RUN.route) % 4];
    return SERIES.arena == 9 ? MAP_BATTLE_SCENE_GYM : MAP_BATTLE_SCENE_NORMAL;
}
