#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "ebt/tactics.h"
#include "constants/pokemon.h"
#include "constants/battle.h"
#include "constants/abilities.h"
#include "constants/moves.h"
#include "constants/items.h"

static struct EbtSituation example(void)
{
    struct EbtSituation f = {.tier=5,.opposingLeft=3,.turn=1};
    f.foe = (struct EbtPiece) {
        .level=50, .stats={180,120,110,110,110,110}, .bar=48,
        .stages={6,6,6,6,6,6,6,6}, .types={TYPE_NORMAL,TYPE_NORMAL}
    };
    for (unsigned i=0;i<3;i++)
        f.own[i]=f.foe;
    f.own[0].stats[STAT_SPEED]=140;
    f.moves[0][0]=(struct EbtOption){MOVE_EARTHQUAKE,100,TYPE_GROUND,100,10,0};
    f.moves[0][1]=(struct EbtOption){MOVE_ICE_BEAM,95,TYPE_ICE,100,10,0};
    return f;
}

static struct EbtPlan decision(const struct EbtSituation *f)
{
    struct EbtPlan p={0};
    EbtThink(f,0,&p);
    return p;
}

static void tactics(void)
{
    struct EbtSituation f=example();
    f.foe.types[0]=TYPE_ELECTRIC;
    f.foe.types[1]=TYPE_ELECTRIC;
    assert(decision(&f).move==0);
    f.foe.ability=ABILITY_LEVITATE;
    assert(decision(&f).move==1);
    f.blocked=2;
    assert(decision(&f).move==0);
    f=example();
    f.style=EBT_RELAY;
    f.moves[0][0]=(struct EbtOption){MOVE_SWORDS_DANCE,0,TYPE_NORMAL,0,20,0};
    f.moves[0][1]=(struct EbtOption){MOVE_BATON_PASS,0,TYPE_NORMAL,0,20,0};
    assert(decision(&f).move==0);
    f.own[0].stages[STAT_ATK]=8;
    assert(decision(&f).move==1);
    f.own[1].bar=f.own[2].bar=0;
    assert(decision(&f).move==0);
    f=example();
    f.style=EBT_RAIN;
    f.moves[0][1]=(struct EbtOption){MOVE_RAIN_DANCE,0,TYPE_WATER,0,5,0};
    assert(decision(&f).move==1);
    f.weather=B_WEATHER_RAIN;
    assert(decision(&f).move==0);
    f=example();
    f.moves[0][1]=(struct EbtOption){MOVE_SPORE,0,TYPE_GRASS,100,10,0};
    assert(decision(&f).move==1);
    f.foe.status=STATUS1_PARALYSIS;
    assert(decision(&f).move==0);
    f=example();
    f.own[0].bar=15;
    f.moves[0][0]=(struct EbtOption){MOVE_RECOVER,0,TYPE_NORMAL,0,10,0};
    assert(decision(&f).move==0);
    f.own[0].bar=48;
    assert(decision(&f).move==1);
    f=example();
    f.foe.bar=3;
    f.foe.stats[STAT_SPEED]=180;
    f.moves[0][1]=(struct EbtOption){MOVE_QUICK_ATTACK,40,TYPE_NORMAL,100,20,1};
    assert(decision(&f).move==1);
    f=example();
    f.own[0].types[0]=TYPE_ROCK;
    f.foe.types[0]=f.foe.types[1]=TYPE_FIGHTING;
    f.own[1].types[0]=f.own[1].types[1]=TYPE_GHOST;
    f.moves[1][0]=(struct EbtOption){MOVE_PSYCHIC,90,TYPE_PSYCHIC,100,10,0};
    f.last=MOVE_BRICK_BREAK;
    f.observed[0]=(struct EbtOption){MOVE_BRICK_BREAK,75,TYPE_FIGHTING,100,0,0};
    f.foe.gear=ITEM_CHOICE_BAND;
    assert(decision(&f).reserve==1);
    f.trapped=1;
    assert(decision(&f).reserve==EBT_ROSTER);
    f.trapped=0;
    f.entry=1;
    assert(decision(&f).reserve==EBT_ROSTER);
    f=example();
    f.perish=1;
    assert(decision(&f).reserve!=EBT_ROSTER);
}

static void sweep(void)
{
    unsigned count=0;
    for (unsigned tier=0;tier<=5;tier++)
        for (unsigned type=0;type<18;type++)
            for (unsigned mask=0;mask<15;mask++)
                for (unsigned bar=1;bar<=48;bar++) {
                    struct EbtSituation f=example();
                    f.tier=tier;
                    f.foe.types[0]=f.foe.types[1]=type;
                    f.foe.bar=bar;
                    f.blocked=mask;
                    f.moves[0][2]=(struct EbtOption){MOVE_TOXIC,0,TYPE_POISON,85,5,0};
                    f.moves[0][3]=(struct EbtOption){MOVE_PROTECT,0,TYPE_NORMAL,0,5,0};
                    f.own[1].bar=0;
                    struct EbtSituation original=f;
                    struct EbtPlan p=decision(&f),q=decision(&f);
                    assert(p.move<4 && !(mask & (1u<<p.move)));
                    assert(p.reserve==EBT_ROSTER || p.reserve==2);
                    assert(p.move==q.move && p.reserve==q.reserve && p.score==q.score);
                    EbtThink(&f,1,&q);
                    assert(q.reserve==2);
                    assert(memcmp(&original,&f,sizeof(f))==0);
                    ++count;
                }
    printf("PASS: %u public situations, choices, bench, immunities, status, weather, passing and recovery\n",count);
}

int main(void)
{
    tactics();
    sweep();
    return 0;
}
