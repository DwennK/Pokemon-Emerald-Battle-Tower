#include "ebt/tactics.h"
#include "constants/pokemon.h"
#include "constants/battle.h"
#include "constants/abilities.h"
#include "constants/moves.h"
#include "constants/items.h"
#include "constants/species.h"

// These estimates rank choices. Battle scripts alone roll and apply damage.
// Work in 48-pixel units so the opponent cannot distinguish two identical bars.
static int AtMost(int value, int bound) { return value < bound ? value : bound; }
static int AtLeast(int value, int bound) { return value > bound ? value : bound; }

static int Has(const struct EbtPiece *mon, unsigned type)
{
    return mon->types[0] == type || mon->types[1] == type;
}

static int Stat(const struct EbtPiece *p, unsigned key)
{
    int diff = p->stages[key] - DEFAULT_STAT_STAGE;
    int a = p->stats[key];
    return diff > 0 ? a * (2+diff) / 2 : 2*a / (2-diff);
}

static int Pace(const struct EbtPiece *p, unsigned weather)
{
    int pace = Stat(p,STAT_SPEED);
    if ((p->ability == ABILITY_SWIFT_SWIM && (weather & B_WEATHER_RAIN))
        || (p->ability == ABILITY_CHLOROPHYLL && (weather & B_WEATHER_SUN)))
        pace *= 2;
    if (p->status & STATUS1_PARALYSIS)
        pace /= 4;
    return pace;
}

static int Power(const struct EbtPiece *p, const struct EbtOption *opt, unsigned weather)
{
    switch (opt->move)
    {
    case MOVE_RETURN: return 102;
    case MOVE_DOUBLE_KICK:
    case MOVE_BONEMERANG:
    case MOVE_TWINEEDLE: return 2*opt->power;
    case MOVE_FACADE: return p->status & (STATUS1_PSN_ANY|STATUS1_BURN|STATUS1_PARALYSIS) ? 140 : 70;
    case MOVE_REVERSAL:
    case MOVE_FLAIL: return p->bar <= 2 ? 200 : p->bar <= 5 ? 150 : p->bar <= 10 ? 100
                                 : p->bar <= 17 ? 80 : p->bar <= 33 ? 40 : 20;
    case MOVE_ERUPTION:
    case MOVE_WATER_SPOUT: return 150*p->bar/48;
    case MOVE_SOLAR_BEAM: return weather & B_WEATHER_SUN ? opt->power : opt->power/2;
    case MOVE_WEATHER_BALL: return weather ? 100 : 50;
    case MOVE_ROLLOUT: return 55;
    default: return opt->power;
    }
}

static int Damage(const struct EbtPiece *p, const struct EbtPiece *foe,
                  unsigned type, int power, unsigned weather, unsigned screens)
{
    unsigned scale = EbtTypeScale(type,foe->types,foe->ability);
    int physical = type < TYPE_MYSTERY;
    int atk = Stat(p,physical ? STAT_ATK : STAT_SPATK);
    int def = Stat(foe,physical ? STAT_DEF : STAT_SPDEF);
    int damage;
    if (!power || !scale || !foe->stats[0])
        return 0;
    if (physical)
    {
        if (p->ability == ABILITY_HUGE_POWER || p->ability == ABILITY_PURE_POWER
            || (p->gear == ITEM_THICK_CLUB && (p->species == SPECIES_MAROWAK || p->species == SPECIES_CUBONE)))
            atk *= 2;
        if (p->gear == ITEM_CHOICE_BAND)
            atk += atk/2;
        if (p->ability == ABILITY_GUTS && p->status)
            atk += atk/2;
        else if (p->status & STATUS1_BURN)
            atk /= 2;
    }
    else if ((p->gear == ITEM_LIGHT_BALL && p->species == SPECIES_PIKACHU)
          || (p->gear == ITEM_DEEP_SEA_TOOTH && p->species == SPECIES_CLAMPERL))
        atk *= 2;
    if (p->bar <= 16 && ((p->ability == ABILITY_BLAZE && type == TYPE_FIRE)
     || (p->ability == ABILITY_TORRENT && type == TYPE_WATER)
     || (p->ability == ABILITY_OVERGROW && type == TYPE_GRASS)
     || (p->ability == ABILITY_SWARM && type == TYPE_BUG)))
        power += power/2;
    if (screens & (physical ? SIDE_STATUS_REFLECT : SIDE_STATUS_LIGHTSCREEN))
        def *= 2;
    damage = ((2*p->level/5 + 2)*power*atk / AtLeast(def,1))/50 + 2;
    if (Has(p,type))
        damage += damage/2;
    if ((type == TYPE_FIRE && (weather & B_WEATHER_SUN)) || (type == TYPE_WATER && (weather & B_WEATHER_RAIN)))
        damage += damage/2;
    if ((type == TYPE_FIRE && (weather & B_WEATHER_RAIN)) || (type == TYPE_WATER && (weather & B_WEATHER_SUN)))
        damage /= 2;
    damage = damage * scale / 4;
    return AtLeast(1, AtMost(96,44*damage/foe->stats[0]));
}

static int Shot(const struct EbtSituation *f, unsigned pos, const struct EbtOption *opt)
{
    const struct EbtPiece *me = &f->own[pos], *foe = &f->foe;
    unsigned move = opt->move, type = opt->type;
    unsigned screen = move == MOVE_BRICK_BREAK ? 0 : f->theirSide;
    int power = Power(me,opt,f->weather);
    int result;
    if (move == MOVE_WEATHER_BALL && f->weather)
        type = f->weather & B_WEATHER_RAIN ? TYPE_WATER : f->weather & B_WEATHER_SUN ? TYPE_FIRE
             : f->weather & B_WEATHER_HAIL ? TYPE_ICE : TYPE_ROCK;
    if (!power || !EbtTypeScale(type,foe->types,foe->ability))
        return 0;
    if (move == MOVE_SUPER_FANG)
        return foe->bar / 2;
    if ((move == MOVE_SEISMIC_TOSS || move == MOVE_NIGHT_SHADE) && foe->stats[0])
        return (int)me->level * 48 / foe->stats[0];
    result = Damage(me,foe,type,power,f->weather,screen);
    if (move == MOVE_EXPLOSION || move == MOVE_SELF_DESTRUCT)
        result *= 2;
    return result;
}

// Begin with an ordinary same-type attack. Only moves actually announced by
// this species can improve the estimate. Hidden Power's type is never disclosed.
static int Risk(const struct EbtSituation *f, unsigned pos)
{
    const struct EbtPiece *me = &f->own[pos], *foe = &f->foe;
    unsigned i;
    int danger = 0;
    for (i = 0; i < 2; i++)
    {
        int base = Damage(foe,me,foe->types[i],80,f->weather,f->ourSide);
        danger = AtLeast(danger,base);
    }
    for (i = 0; i < 4 && f->tier>=2; i++)
    {
        const struct EbtOption *m = &f->observed[i];
        if (m->power > 1 && m->move != MOVE_HIDDEN_POWER)
        {
            int hit = Damage(foe,me,m->type,Power(foe,m,f->weather),f->weather,f->ourSide);
            if (m->move == f->last && foe->gear == ITEM_CHOICE_BAND)
                return hit;
            danger = AtLeast(danger,hit);
        }
    }
    return foe->status & (STATUS1_SLEEP|STATUS1_FREEZE) ? danger/3 : danger;
}

static int Count(const struct EbtSituation *f)
{
    return (f->own[0].bar != 0) + (f->own[1].bar != 0) + (f->own[2].bar != 0);
}

static int Boosts(const struct EbtPiece *p)
{
    int i, total = 0;
    for (i=1;i<=STAT_SPDEF;i++)
        total += AtLeast(0,p->stages[i] - DEFAULT_STAT_STAGE);
    return total;
}

static int OpposesPhysically(const struct EbtSituation *f)
{
    unsigned i;
    for (i=0;i<4;i++)
        if (f->observed[i].move == f->last && f->observed[i].power > 1)
            return f->observed[i].type < TYPE_MYSTERY;
    return f->foe.stats[STAT_ATK] >= f->foe.stats[STAT_SPATK] || f->foe.gear == ITEM_CHOICE_BAND;
}

static int Recovery(unsigned move)
{
    return move == MOVE_MILK_DRINK || move == MOVE_SOFT_BOILED || move == MOVE_RECOVER
        || move == MOVE_SYNTHESIS || move == MOVE_MOONLIGHT || move == MOVE_MORNING_SUN;
}

static int Support(const struct EbtSituation *f, unsigned move, int danger, int first)
{
    const struct EbtPiece *me = &f->own[f->active], *s = &f->foe;
    int clear = !s->status && !(s->effects & STATUS2_SUBSTITUTE) && !(s->field & STATUS3_YAWN)
           && !(f->theirSide & SIDE_STATUS_SAFEGUARD);
    int calm = me->bar > danger * 2 || me->effects & STATUS2_SUBSTITUTE || s->status & STATUS1_SLEEP;
    int build = f->tier > 2 && !calm ? 53 : 119;
    int relay = f->style == EBT_RELAY && Count(f) > 1;
    int boost = Boosts(me);
    int physical = OpposesPhysically(f);
    unsigned i;
    if (Recovery(move))
    {
        if (me->bar >= 40 || (me->status & STATUS1_TOXIC_POISON && danger > 12))
            return -20;
        if (f->tier > 2 && ((!first && me->bar <= danger) || danger >= 26))
            return 15;
        if (me->bar <= 23 && s->bar > 10)
            return f->style == EBT_WALL ? 188 : 160;
        return me->bar <= 29 ? 102 : 30;
    }
    switch (move)
    {
    case MOVE_SLEEP_POWDER:
    case MOVE_SPORE:
    case MOVE_HYPNOSIS:
    case MOVE_LOVELY_KISS:
    case MOVE_SING:
    case MOVE_YAWN:
        if (!clear || s->ability == ABILITY_INSOMNIA || s->ability == ABILITY_VITAL_SPIRIT)
            return -30;
        if (move == MOVE_SPORE)
            return 212;
        return move == MOVE_YAWN ? 97 : move == MOVE_SING ? 77 : move == MOVE_HYPNOSIS ? 102 : 135;
    case MOVE_GLARE:
    case MOVE_STUN_SPORE:
    case MOVE_THUNDER_WAVE:
        if (!clear || (move == MOVE_THUNDER_WAVE && !EbtTypeScale(TYPE_ELECTRIC,s->types,s->ability))
          || (move == MOVE_GLARE && Has(s,TYPE_GHOST)) || s->ability == ABILITY_LIMBER)
            return -30;
        return s->bar < 11 ? 15 : first ? 83 : 141;
    case MOVE_WILL_O_WISP:
        if (!clear || Has(s,TYPE_FIRE) || s->ability == ABILITY_WATER_VEIL || s->ability == ABILITY_GUTS)
            return -30;
        return physical ? 157 : 60;
    case MOVE_TOXIC:
    case MOVE_POISON_POWDER:
        if (!clear || Has(s,TYPE_STEEL) || Has(s,TYPE_POISON) || s->ability == ABILITY_IMMUNITY
            || s->ability == ABILITY_GUTS)
            return -30;
        return s->bar >= 24 ? 128 : 43;
    case MOVE_LEECH_SEED:
        if (s->field & STATUS3_LEECHSEED || Has(s,TYPE_GRASS) || s->effects & STATUS2_SUBSTITUTE)
            return -30;
        return s->ability == ABILITY_LIQUID_OOZE ? -20 : 121;
    case MOVE_CONFUSE_RAY:
    case MOVE_SWEET_KISS:
        return (s->effects & (STATUS2_CONFUSION|STATUS2_SUBSTITUTE)) || s->ability == ABILITY_OWN_TEMPO ? -30 : 83;
    case MOVE_RAIN_DANCE:
        if (f->weather & B_WEATHER_RAIN || s->ability == ABILITY_AIR_LOCK || s->ability == ABILITY_CLOUD_NINE)
            return -30;
        return f->style == EBT_RAIN || me->ability == ABILITY_SWIFT_SWIM ? 169 : 64;
    case MOVE_SUNNY_DAY:
        if (f->weather & B_WEATHER_SUN || s->ability == ABILITY_AIR_LOCK || s->ability == ABILITY_CLOUD_NINE)
            return -30;
        return f->style == EBT_SUN || me->ability == ABILITY_CHLOROPHYLL ? 169 : 63;
    case MOVE_SWORDS_DANCE:
    case MOVE_DRAGON_DANCE:
    case MOVE_CURSE:
    case MOVE_BULK_UP:
        if (me->stages[STAT_ATK] > 7 || s->bar < 12)
            return 6;
        return build + (relay ? 55 : move == MOVE_DRAGON_DANCE && !first ? 23 : 0);
    case MOVE_BELLY_DRUM:
        if (me->bar <= 24 || me->stages[STAT_ATK] >= 11)
            return -33;
        return calm ? 180 : 30;
    case MOVE_CALM_MIND:
    case MOVE_TAIL_GLOW:
        if (me->stages[STAT_SPATK] >= 8 || s->bar < 14)
            return 4;
        return build + (relay ? 53 : !physical ? 20 : 0);
    case MOVE_AGILITY:
        return me->stages[STAT_SPEED] >= 8 || (first && !relay) ? 4 : build;
    case MOVE_BATON_PASS:
        if (Count(f)<2)
            return -80;
        return boost >= 2 ? 211 : boost || (me->effects & STATUS2_SUBSTITUTE) ? 116 : 5;
    case MOVE_REFLECT:
        return f->ourSide & SIDE_STATUS_REFLECT ? -30 : physical ? 123 : 37;
    case MOVE_LIGHT_SCREEN:
        return f->ourSide & SIDE_STATUS_LIGHTSCREEN ? -30 : physical ? 40 : 118;
    case MOVE_SPIKES:
        if (f->theirHazards >= 3 || f->opposingLeft == 1)
            return -31;
        return !f->theirHazards ? 126 : f->theirHazards == 1 ? 82 : 50;
    case MOVE_ROAR:
    case MOVE_WHIRLWIND:
        if (f->opposingLeft == 1 || s->ability == ABILITY_SUCTION_CUPS)
            return -40;
        return Boosts(s)>=2 ? 199 : f->theirHazards && f->lastOwn != move ? 82 : 5;
    case MOVE_HAZE:
        return Boosts(s) > boost+1 ? 190 : -10;
    case MOVE_REST:
        if (me->bar >= 45 || me->status & STATUS1_SLEEP)
            return -30;
        if (me->gear == ITEM_CHESTO_BERRY || me->gear == ITEM_LUM_BERRY)
            return me->bar < 24 ? 191 : 41;
        return (me->bar < 17 || (me->bar < 32 && me->status)) && danger < 19 ? 137 : 2;
    case MOVE_WISH:
        return me->bar < 34 && !f->wish ? 118 : 5;
    case MOVE_PROTECT:
        if (f->guardUses || f->lastOwn == MOVE_PROTECT)
            return -20;
        if (f->wish || s->status & (STATUS1_PSN_ANY|STATUS1_BURN) || s->field & STATUS3_LEECHSEED
            || s->effects & STATUS2_MULTIPLETURNS)
            return 182;
        return me->gear == ITEM_LEFTOVERS && me->bar < 30 ? 78 : f->entry ? 58 : 12;
    case MOVE_PAIN_SPLIT:
        return s->bar - me->bar > 12 ? 169 : 1;
    case MOVE_DESTINY_BOND:
        if (f->lastOwn == move || s->bar < 11)
            return -25;
        return (danger >= me->bar && first) || me->bar <= 10 ? 184 : 14;
    case MOVE_SUBSTITUTE:
        if (me->bar <= 12 || me->effects & STATUS2_SUBSTITUTE)
            return -22;
        return calm || relay ? 134 : 31;
    case MOVE_ENCORE:
    case MOVE_DISABLE:
        if (!f->last || s->effects & STATUS2_SUBSTITUTE || f->lastOwn == move)
            return -33;
        for (i=0;i<4;i++)
            if (f->observed[i].move == f->last)
                return (move == MOVE_DISABLE) == (f->observed[i].power > 0) ? 140 : 20;
        return 0;
    case MOVE_HEAL_BELL:
        for (i=0;i<3;i++)
            if (f->own[i].status && f->own[i].bar)
                return 120;
        return -25;
    case MOVE_REFRESH: return me->status ? 99 : -50;
    case MOVE_FEATHER_DANCE:
    case MOVE_CHARM: return physical && s->stages[STAT_ATK]>=6 ? 123 : -11;
    case MOVE_SCREECH: return s->stages[STAT_DEF]>=6 ? 78 : -11;
    case MOVE_METAL_SOUND: return s->stages[STAT_SPDEF]>=6 ? 82 : -11;
    case MOVE_BARRIER:
    case MOVE_HARDEN:
    case MOVE_DEFENSE_CURL: return physical && me->stages[STAT_DEF]<=7 ? 78 : 3;
    case MOVE_AMNESIA: return !physical && me->stages[STAT_SPDEF]<=7 ? 96 : 2;
    case MOVE_TAUNT: return f->lastOwn != move && !physical ? 80 : 6;
    case MOVE_PERISH_SONG:
        return s->field & STATUS3_PERISH_SONG ? -50 : f->opposingLeft==1 && Count(f)>1 ? 181 : 47;
    case MOVE_TRICK: return me->gear == ITEM_CHOICE_BAND && !physical ? 130 : 0;
    case MOVE_TRANSFORM: return 270;
    case MOVE_SPLASH: return -90;
    default: return move == f->lastOwn ? 0 : 26;
    }
}

// A dangerous matchup makes a switch plausible. Prefer a move that also
// covers *possible* replacements; unseen members remain equally plausible.
static int CoverSwitch(const struct EbtSituation *f, const struct EbtOption *opt, int threat)
{
    int weight = 0, sum = 0;
    unsigned i;
    if (f->tier < 4 || f->opposingLeft < 2 || threat < f->foe.bar || opt->type == TYPE_MYSTERY)
        return 0;
    for (i=0;i<6;i++)
    {
        const struct EbtVisibleMember *m = &f->preview.members[i];
        if (m->speciesId && m->speciesId != f->foe.species && !(f->memory[i]&2))
        {
            int value = EbtTypeScale(opt->type,m->types,f->knownAbility[i]);
            int w = f->memory[i] & 1 ? 3 : 1;
            weight += w;
            sum += w * (AtMost(9,value) - 4);
        }
    }
    if (!weight)
        return 0;
    return sum * (f->tier==5 ? 7 : 3) / weight;
}

static int Rate(const struct EbtSituation *f, const struct EbtOption *opt, int danger, int first)
{
    unsigned move = opt->move;
    const struct EbtPiece *me = &f->own[f->active], *foe = &f->foe;
    int acc = opt->accuracy ? opt->accuracy : 100;
    int hit, score, last;
    if (move == MOVE_COUNTER || move == MOVE_MIRROR_COAT)
    {
        if ((move == MOVE_COUNTER && Has(foe,TYPE_GHOST))
         || (move == MOVE_MIRROR_COAT && Has(foe,TYPE_DARK)))
            return -70;
        return (move == MOVE_COUNTER) == OpposesPhysically(f) ? 127 : 16;
    }
    if (!opt->power)
        return Support(f,move,danger,first);
    if (move == MOVE_FAKE_OUT && (!f->entry || foe->ability == ABILITY_INNER_FOCUS))
        return -45;
    if (move == MOVE_THUNDER)
        acc = f->weather & B_WEATHER_RAIN ? 100 : f->weather & B_WEATHER_SUN ? 50 : acc;
    if (me->ability == ABILITY_COMPOUND_EYES)
        acc = AtMost(100,acc*13/10);
    if (me->ability == ABILITY_HUSTLE && opt->type < TYPE_MYSTERY)
        acc = acc*4/5;
    if (f->tier < 2)
    {
        score = Power(me,opt,f->weather);
        if (!EbtTypeScale(opt->type,foe->types,foe->ability))
            return -80;
        if (f->tier)
        {
            score = score * EbtTypeScale(opt->type,foe->types,foe->ability)/4;
            if (Has(me,opt->type))
                score += score/2;
        }
        if (move == MOVE_EXPLOSION || move == MOVE_SELF_DESTRUCT)
            score = me->bar > 13 ? 9 : 112;
        return score*acc/100;
    }
    hit = Shot(f,f->active,opt);
    if (!hit)
        return -74;
    last = Count(f)==1;
    if (move == MOVE_EXPLOSION || move == MOVE_SELF_DESTRUCT)
    {
        if (foe->ability == ABILITY_DAMP || foe->effects & STATUS2_SUBSTITUTE || last)
            return -99;
        if (me->bar > 17 && danger < me->bar && foe->bar < 32)
            return 15;
        if (me->bar > 28 && danger < me->bar && f->style != EBT_BURST)
            return 38;
    }
    if (move == MOVE_FOCUS_PUNCH && !(me->effects & STATUS2_SUBSTITUTE) && !(foe->status & STATUS1_SLEEP))
        return 7;
    score = 16 + 4*AtMost(hit,foe->bar);
    if (hit >= foe->bar)
    {
        score = 242 + AtMost(hit-foe->bar,18);
        if (f->tier>=4 && hit >= foe->bar+4)
            score += 12;
        if (opt->priority>0 && !first)
            score += 86;
        if (foe->effects & STATUS2_DESTINY_BOND && Count(f) == 1)
            score /= 5;
    }
    else if (opt->priority > 0 && !first && danger >= me->bar)
        score += 110;
    if (move == MOVE_FAKE_OUT && !(foe->effects & STATUS2_SUBSTITUTE))
        score += 164;
    if (move == MOVE_RAPID_SPIN && f->hazards && !last)
        score += 106;
    if (move == MOVE_BRICK_BREAK && (f->theirSide & (SIDE_STATUS_REFLECT|SIDE_STATUS_LIGHTSCREEN)))
        score += 54;
    if (move == MOVE_GIGA_DRAIN && me->bar <= 32)
        score += foe->ability == ABILITY_LIQUID_OOZE ? -48 : 25;
    if (move == MOVE_KNOCK_OFF && foe->gear)
        score += 42;
    if ((move == MOVE_PSYCHO_BOOST || move == MOVE_OVERHEAT) && me->gear != ITEM_WHITE_HERB
         && f->opposingLeft>1)
        score -= 24;
    if ((move == MOVE_EXPLOSION || move == MOVE_SELF_DESTRUCT) && me->bar > 12)
        score -= 40;
    if (f->tier>=4)
    {
        if (opt->pp == 1 && hit < foe->bar)
            score -= 9;
        if (f->lastOwn == move && f->history >= 2 && f->foe.bar >= 43)
            score -= 12;
        if (move == MOVE_PURSUIT && Has(foe,TYPE_PSYCHIC))
            score += 32;
        score += CoverSwitch(f,opt,hit);
    }
    return score*acc/100;
}

static int BestHit(const struct EbtSituation *f, unsigned pos)
{
    int result = 0;
    unsigned i;
    for (i=0;i<4;i++)
    {
        const struct EbtOption *m = &f->moves[pos][i];
        int hit;
        if (!m->pp || !m->move || !m->power || m->move == MOVE_EXPLOSION || m->move == MOVE_SELF_DESTRUCT
        || (pos==f->active && (f->blocked & (1u<<i))))
            continue;
        hit = Shot(f,pos,m);
        if (hit > result)
            result=hit;
    }
    return result;
}

static int Position(const struct EbtSituation *f, unsigned pos, int risk, int first)
{
    const struct EbtPiece *p = &f->own[pos];
    int hit = BestHit(f,pos);
    int score = 2*AtMost(hit,f->foe.bar) - 2*AtMost(risk,p->bar) + p->bar/2;
    if (first && hit >= f->foe.bar)
        score += 55;
    if (!first && risk >= p->bar)
        score -= 53;
    if (p->status & (STATUS1_SLEEP|STATUS1_FREEZE))
        score -= 50;
    if (p->ability == ABILITY_SHADOW_TAG || p->ability == ABILITY_INTIMIDATE)
        score += 16;
    if (p->effects & STATUS2_SUBSTITUTE)
        score += 34;
    if (pos == f->active)
    {
        score += Boosts(p)*17;
        if (f->fatigue)
            score -= 46;
        if (p->gear == ITEM_CHOICE_BAND && !hit)
            score -= 95;
        if (f->tier >= 4 && (p->field & (STATUS3_LEECHSEED | STATUS3_YAWN) || p->effects & STATUS2_CURSED))
            score -= 38;
        if (f->tier >= 4 && p->ability == ABILITY_NATURAL_CURE && p->status)
            score -= 16;
        if (f->perish == 1)
            score -= 500;
    }
    else if (f->hazards && !Has(p,TYPE_FLYING) && p->ability != ABILITY_LEVITATE)
        score -= f->hazards*9;
    return score;
}

void EbtThink(const struct EbtSituation *f, uint8_t forced, struct EbtPlan *plan)
{
    unsigned i;
    const struct EbtPiece *p = &f->own[f->active];
    int speed = Pace(&f->foe,f->weather);
    int first = Pace(p,f->weather) > speed;
    int danger = Risk(f,f->active);
    int top, best = -999;
    plan->move = 0;
    plan->reserve = EBT_ROSTER;
    plan->advantage = 0;
    for (i=0;i<4;i++)
    {
        const struct EbtOption *opt = &f->moves[f->active][i];
        int score;
        if (!opt->move || !opt->pp || (f->blocked & (1u << i)))
            continue;
        score = Rate(f,opt,danger,first);
        if (!f->tier && score > 0 && ((f->turn + f->history)&3) == i)
            score += 52;
        if (score > best)
        {
            best = score;
            plan->move = i;
        }
    }
    plan->score = best;
    if (!forced && (f->tier < 2 || f->trapped || (f->entry && !(f->tier == 5 && !f->turn))
        || (f->perish != 1 && !f->fatigue && best >= 206 && (first || danger < p->bar
        || f->moves[f->active][plan->move].priority > 0))))
        return;
    if (!forced && f->perish != 1 && !f->fatigue && (p->bar <= 7 && danger < 38))
        return;
    top = forced ? -999 : Position(f,f->active,danger,first) + 77 - f->tier*8
                       - (f->rematch && f->tier==5 ? 5 : 0);
    for (i=0;i<3;i++)
    {
        const struct EbtPiece *alt = &f->own[i];
        int value, risk;
        if (i == f->active || !alt->bar)
            continue;
        risk = Risk(f,i);
        value = Position(f,i,risk,Pace(alt,f->weather)>speed);
        if (!forced)
        {
            value -= risk + 15;
            if (f->perish != 1 && (risk >= alt->bar || (risk >= danger && best>=120)))
                continue;
        }
        if (value > top)
        {
            plan->advantage = value - top;
            plan->reserve = i;
            top = value;
        }
    }
}
