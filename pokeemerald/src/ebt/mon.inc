#include "ebt_game.h"

// Full fixed sets do not need to learn and forget every level-up move.
// Fill a fresh, empty BoxPokemon once. Use the same native substructure order,
// checksum, encryption, experience table and stat routine for cards and combat.
bool8 EbtCreateMon(struct Pokemon *mon, u16 id, u16 item)
{
    const struct EbtSet *s = EbtGetSet(id);
    struct BoxPokemon *box = &mon->box;
    struct PokemonSubstruct0 *base;
    struct PokemonSubstruct1 *moves;
    struct PokemonSubstruct2 *ev;
    struct PokemonSubstruct3 *misc;
    u8 i;
    const u8 *name;
    if (!s || !EbtAllowed(item, s->speciesId))
        return FALSE;
    ZeroMonData(mon);
    box->personality = s->personality;
    box->otId = EBT_OT;
    box->language = gGameLanguage;
    box->hasSpecies = TRUE;
    name = EbtName(s->speciesId);
    memset(box->nickname, EOS, sizeof(box->nickname));
    for (i = 0; i < POKEMON_NAME_LENGTH && name[i] != EOS; i++)
        box->nickname[i] = name[i];
    memcpy(box->otName, gSaveBlock2Ptr->playerName, PLAYER_NAME_LENGTH);

    base = &GetSubstruct(box, s->personality, 0)->type0;
    moves = &GetSubstruct(box, s->personality, 1)->type1;
    ev = &GetSubstruct(box, s->personality, 2)->type2;
    misc = &GetSubstruct(box, s->personality, 3)->type3;
    base->species = s->speciesId;
    base->heldItem = item;
    base->experience = gExperienceTables[gSpeciesInfo[s->speciesId].growthRate][s->level];
    base->friendship = MAX_FRIENDSHIP;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        moves->moves[i] = s->moves[i];
        moves->pp[i] = gBattleMoves[s->moves[i]].pp;
    }
    ev->hpEV = s->ev[EBT_HP];
    ev->attackEV = s->ev[EBT_ATK];
    ev->defenseEV = s->ev[EBT_DEF];
    ev->speedEV = s->ev[EBT_SPEED];
    ev->spAttackEV = s->ev[EBT_SP_ATK];
    ev->spDefenseEV = s->ev[EBT_SP_DEF];
    misc->hpIV = s->iv[EBT_HP];
    misc->attackIV = s->iv[EBT_ATK];
    misc->defenseIV = s->iv[EBT_DEF];
    misc->speedIV = s->iv[EBT_SPEED];
    misc->spAttackIV = s->iv[EBT_SP_ATK];
    misc->spDefenseIV = s->iv[EBT_SP_DEF];
    misc->abilityNum = s->abilitySlot;
    misc->metLocation = GetCurrentRegionMapSectionId();
    misc->metLevel = s->level;
    misc->metGame = gGameVersion;
    misc->pokeball = ITEM_POKE_BALL;
    misc->otGender = gSaveBlock2Ptr->playerGender;
    box->checksum = CalculateBoxMonChecksum(box);
    EncryptBoxMon(box);
    CalculateMonStats(mon);
    mon->hp = mon->maxHP;
    return TRUE;
}
