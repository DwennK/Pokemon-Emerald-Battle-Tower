#ifndef EBT_STRATEGY_H
#define EBT_STRATEGY_H

#include "ebt/selection.h"

enum EbtStyle {
    EBT_RUSH, EBT_WALL, EBT_SUN, EBT_RAIN, EBT_RELAY, EBT_STATUS,
    EBT_PIVOT, EBT_TRICK, EBT_SAND, EBT_FROST, EBT_PRESSURE, EBT_BURST
};

// Only public team information crosses this API. Coverage describes the CPU's
// own options. No set ID, private player data or input state is passed in.
enum EbtTrait {
    EBT_WET = 1, EBT_DRY = 2, EBT_SWIM = 4, EBT_GROW = 8,
    EBT_PASS = 16, EBT_RECEIVE = 32, EBT_TRAP = 64, EBT_HAZARD = 128,
    EBT_HEAL = 256, EBT_SPEED_CONTROL = 512, EBT_BOOM = 1024, EBT_PHAZE = 2048,
    EBT_SLEEP = 4096, EBT_WALLBREAK = 8192, EBT_COLD = 16384, EBT_AUTO = 32768
};

struct EbtProfile {
    uint8_t ability, physical, special, bulk, pace;
};

struct EbtCoverage {
    uint8_t types[4], power[4], support, speed;
    uint16_t traits;
    struct EbtProfile self;
};

struct EbtChoices {
    struct EbtPublicTeam own;
    struct EbtCoverage options[EBT_ROSTER];
    struct EbtProfile publicFoe[EBT_ROSTER];  /* species base stats and unambiguous ability only */
    uint8_t skill, style, cap, night;
};

uint8_t EbtEffect(uint8_t type, const uint8_t *defense);
uint8_t EbtTypeScale(uint8_t type, const uint8_t *defense, uint8_t ability);
uint8_t EbtDecideOrder(const struct EbtChoices *cpu, const struct EbtPublicTeam *opponent, struct EbtOrder *out);
#endif
