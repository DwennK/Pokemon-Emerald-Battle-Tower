#ifndef EBT_COMPETITION_H
#define EBT_COMPETITION_H

#include <stdint.h>

enum { EBT_ROSTER = 6, EBT_ACTIVE = 3, EBT_MODELS = 10, EBT_RULES = 4 };
enum EbtRuleId { EBT_LOW = 1, EBT_SMALL = 2, EBT_MIDDLE = 3, EBT_SUPREME = 4 };
enum EbtLanguage { EBT_FR, EBT_EN, EBT_LANGUAGES };
enum EbtMode { EBT_CUP, EBT_CHAMPIONS, EBT_FREE };
enum EbtPhase { EBT_IDLE, EBT_PREVIEW, EBT_BATTLE, EBT_RESULT, EBT_RETRY, EBT_FINISHED };

struct EbtRule {
    uint8_t id, minLevel, maxLevel, levelSumLimit; /* 0 = no cap */
    uint8_t divisions, rounds, initialRetries, uniqueItems;
    uint8_t needsSizePolicy; /* eligibility policy not supplied yet */
    const char *label[EBT_LANGUAGES];
};

extern const struct EbtRule ebtRules[EBT_RULES];
const struct EbtRule *EbtFindRule(uint8_t id);
const char *EbtRuleLabel(uint8_t id, unsigned language);
unsigned EbtCupMatchCount(void);

struct EbtSlot {
    uint16_t setId, itemId; /* item 0 = empty */
};

struct EbtRoster {
    struct EbtSlot slots[EBT_ROSTER];
};

/* Transient session value. Never serialize the raw compiler layout. */
struct EbtRun {
    struct EbtRoster locked;
    uint32_t encounterId;
    uint16_t opponentId, dataVersion;
    uint8_t mode, route, ruleId, division, round, retries, phase;
};

#endif
