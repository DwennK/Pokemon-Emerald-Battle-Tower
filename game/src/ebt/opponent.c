#include "global.h"
#include "ebt_event.h"
#include "ebt/tactics.h"
#include "battle.h"
#include "battle_util.h"
#include "constants/abilities.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "pokemon.h"

// All team analysis after team preview uses this view. The policy module
// cannot read engine state. New encounters start with an empty move history.
struct Notes
{
    u16 revealed[EBT_ROSTER][4];
    u8 prior, fainted, streak;
    u16 last;
};

EWRAM_DATA static struct EbtSituation sField = {0};
EWRAM_DATA static struct EbtPlan sIntent = {0};
EWRAM_DATA static struct Notes sNotes = {0};

static u8 KnownAbility(u16 species)
{
    const u8 *ids = gSpeciesInfo[species].abilities;
    if (!ids[1] || ids[0] == ids[1])
        return ids[0];
    return ABILITY_NONE;
}

static void Option(struct EbtOption *out, u16 move, u8 pp)
{
    const struct BattleMove *m = &gBattleMoves[move];
    out->move = move;
    out->pp = pp;
    out->type = m->type;
    out->power = m->power;
    out->priority = m->priority;
    out->accuracy = m->accuracy;
}

void EbtStartThinking(void)
{
    u8 i;
    memset(&sField,0,sizeof(sField));
    memset(&sIntent,0,sizeof(sIntent));
    memset(&sNotes,0,sizeof(sNotes));
    sNotes.prior = EBT_ROSTER;
    sField.preview = SERIES.playerView;
    sField.tier = SERIES.skill;
    sField.style = EbtCurrentRival()->style;
    sField.rematch = RUN.route && RUN.mode != EBT_FREE;
    for (i=0;i<EBT_ROSTER;i++)
        sField.knownAbility[i] = KnownAbility(sField.preview.members[i].speciesId);
}

static u16 Estimate(u8 base, u8 level)
{
    return (2*base+48)*level/100 + 5;
}

static u8 Gauge(const struct BattlePokemon *mon)
{
    return mon->maxHP ? (48*mon->hp + mon->maxHP - 1) / mon->maxHP : 0;
}

// Never transfer a player's private stats, PP, secondary ability or moves.
// The visible species supplies a neutral estimate including speed and bulk.
static void Observe(u8 target)
{
    const struct BattlePokemon *mon = &gBattleMons[target];
    const struct SpeciesInfo *data = &gSpeciesInfo[mon->species];
    struct EbtPiece *s = &sField.foe;
    u8 i, slot, revealed = gBattleResources->battleHistory->abilities[target];
    u16 printed = gLastPrintedMoves[target];
    memset(s,0,sizeof(*s));
    memset(sField.observed,0,sizeof(sField.observed));
    s->species = mon->species;
    s->level = mon->level;
    s->status = mon->status1 & (STATUS1_ANY ^ STATUS1_SLEEP);
    if (mon->status1 & STATUS1_SLEEP)
        s->status |= 1;
    s->effects = mon->status2 & (STATUS2_SUBSTITUTE|STATUS2_DESTINY_BOND|STATUS2_MULTIPLETURNS);
    if (mon->status2 & STATUS2_CONFUSION)
        s->effects |= 1;
    s->field = gStatuses3[target] & (STATUS3_LEECHSEED|STATUS3_PERISH_SONG);
    if (gStatuses3[target] & STATUS3_YAWN)
        s->field |= STATUS3_YAWN;
    s->bar = Gauge(mon);
    s->types[0] = mon->types[0];
    s->types[1] = mon->types[1];
    memcpy(s->stages,mon->statStages,sizeof(s->stages));
    s->stats[STAT_HP] = s->species == SPECIES_SHEDINJA ? 1 : Estimate(data->baseHP,s->level) + s->level + 5;
    s->stats[STAT_ATK] = Estimate(data->baseAttack,s->level);
    s->stats[STAT_DEF] = Estimate(data->baseDefense,s->level);
    s->stats[STAT_SPEED] = Estimate(data->baseSpeed,s->level);
    s->stats[STAT_SPATK] = Estimate(data->baseSpAttack,s->level);
    s->stats[STAT_SPDEF] = Estimate(data->baseSpDefense,s->level);
    s->ability = revealed ? revealed : KnownAbility(mon->species);
    sField.last = printed < MOVES_COUNT ? printed : MOVE_NONE;
    if (sNotes.fainted < gBattleResults.playerFaintCounter && sNotes.prior < EBT_ROSTER)
        sField.memory[sNotes.prior] |= 2;
    sNotes.fainted = gBattleResults.playerFaintCounter;
    sField.opposingLeft = sNotes.fainted < 3 ? 3 - sNotes.fainted : 0;
    for (slot=0;slot<EBT_ROSTER;slot++)
        if (sField.preview.members[slot].speciesId == mon->species)
            break;
    sNotes.prior = slot;
    if (slot < EBT_ROSTER)
    {
        sField.memory[slot] |= 1;
        s->gear = sField.preview.members[slot].itemId;
        if (revealed)
            sField.knownAbility[slot] = revealed;
        s->ability = sField.knownAbility[slot];
        if (sField.last)
        {
            for (i=0;i<4;i++)
                if (!sNotes.revealed[slot][i] || sNotes.revealed[slot][i] == sField.last)
                {
                    sNotes.revealed[slot][i] = sField.last;
                    break;
                }
        }
        for (i=0;i<4;i++)
            Option(&sField.observed[i],sNotes.revealed[slot][i],0);
    }
}

static void Active(u8 battler, u8 pos)
{
    const struct BattlePokemon *me = &gBattleMons[battler];
    struct EbtPiece *p = &sField.own[pos];
    u8 i;
    p->species = me->species;
    p->types[0] = me->types[0];
    p->types[1] = me->types[1];
    p->ability = me->ability;
    p->gear = me->item;
    p->level = me->level;
    p->status = me->status1;
    p->effects = me->status2;
    p->field = gStatuses3[battler];
    p->bar = Gauge(me);
    p->stats[0] = me->maxHP;
    p->stats[1] = me->attack;
    p->stats[2] = me->defense;
    p->stats[3] = me->speed;
    p->stats[4] = me->spAttack;
    p->stats[5] = me->spDefense;
    memcpy(p->stages,me->statStages,sizeof(p->stages));
    for (i=0;i<4;i++)
    {
        struct EbtOption *m = &sField.moves[pos][i];
        Option(m,me->moves[i],me->pp[i]);
        if (m->move == MOVE_HIDDEN_POWER)
        {
            u16 bits = (me->hpIV & 1) + (me->attackIV & 1)*2 + (me->defenseIV & 1)*4
                     + (me->speedIV & 1)*8 + (me->spAttackIV & 1)*16 + (me->spDefenseIV & 1)*32;
            m->type = bits * 15 / 63 + 1;
            if (m->type >= TYPE_MYSTERY)
                m->type++;
            m->power = 70;
        }
    }
}

static void Reserve(u8 pos)
{
    struct Pokemon *src = &gEnemyParty[pos];
    struct EbtPiece *p = &sField.own[pos];
    const struct EbtSet *set = EbtGetSet(EbtCurrentRival()->party.slots[SERIES.cpu.indices[pos]].setId);
    u8 i;
    memset(p,0,sizeof(*p));
    if (!set || !src->hp || !src->maxHP)
        return;
    p->species = set->speciesId;
    p->gear = GetMonData(src,MON_DATA_HELD_ITEM);
    p->ability = GetAbilityBySpecies(p->species,set->abilitySlot);
    p->status = src->status;
    p->bar = (48*src->hp+src->maxHP-1)/src->maxHP;
    p->level = src->level;
    p->types[0] = gSpeciesInfo[p->species].types[0];
    p->types[1] = gSpeciesInfo[p->species].types[1];
    p->stats[0] = src->maxHP;
    p->stats[1] = src->attack;
    p->stats[2] = src->defense;
    p->stats[3] = src->speed;
    p->stats[4] = src->spAttack;
    p->stats[5] = src->spDefense;
    memset(p->stages,DEFAULT_STAT_STAGE,sizeof(p->stages));
    for (i=0;i<4;i++)
    {
        struct EbtOption *m = &sField.moves[pos][i];
        Option(m,set->moves[i],GetMonData(src,MON_DATA_PP1+i));
        m->type = EbtMoveType(set,m->move);
        m->power = EbtMovePower(set,m->move);
    }
}

u8 EbtOpponentSwitch(u8 battler, bool8 forced)
{
    const struct BattlePokemon *me = &gBattleMons[battler];
    const struct DisableStruct *state = &gDisableStructs[battler];
    u8 i, pos = gBattlerPartyIndexes[battler];
    if (pos >= EBT_ACTIVE)
        return PARTY_SIZE;
    sField.active = pos;
    sField.turn = gBattleResults.battleTurnCounter;
    sField.entry = state->isFirstTurn;
    sField.lastOwn = gLastPrintedMoves[battler];
    sField.guardUses = state->protectUses;
    sField.fatigue = me->ability == ABILITY_TRUANT && state->truantCounter;
    sField.perish = gStatuses3[battler] & STATUS3_PERISH_SONG ? state->perishSongTimer : 0;
    sField.trapped = (me->status2 & (STATUS2_WRAPPED|STATUS2_ESCAPE_PREVENTION)) || (gStatuses3[battler] & STATUS3_ROOTED);
    sField.ourSide = gSideStatuses[B_SIDE_OPPONENT];
    sField.theirSide = gSideStatuses[B_SIDE_PLAYER];
    sField.hazards = gSideTimers[B_SIDE_OPPONENT].spikesAmount;
    sField.theirHazards = gSideTimers[B_SIDE_PLAYER].spikesAmount;
    sField.wish = gWishFutureKnock.wishCounter[battler];
    sField.history = !forced && sNotes.last && sNotes.last == sField.lastOwn ? sNotes.streak+1 : 0;
    sNotes.streak = sField.history;
    sNotes.last = sField.lastOwn;
    sField.blocked = forced ? 0 : CheckMoveLimitations(battler,0,MOVE_LIMITATIONS_ALL);
    Observe(BATTLE_OPPOSITE(battler));
    sField.weather = me->ability == ABILITY_CLOUD_NINE || me->ability == ABILITY_AIR_LOCK
        || sField.foe.ability == ABILITY_AIR_LOCK || sField.foe.ability == ABILITY_CLOUD_NINE ? 0 : gBattleWeather;
    for (i=0;i<EBT_ACTIVE;i++)
    {
        if (i == pos)
            Active(battler,pos);
        else
            Reserve(i);
    }
    EbtThink(&sField,forced,&sIntent);
    return sIntent.reserve;
}

// Move and switch are scored together, before the move-selection prompt.
// A rejected voluntary switch falls through to the already committed move.
u8 EbtOpponentMove(u8 battler)
{
    return sIntent.move;
}
