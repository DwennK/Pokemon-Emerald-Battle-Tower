#include "ebt/competition.h"

const struct EbtRule *EbtFindRule(uint8_t id)
{
    unsigned i;
    for (i = 0; i < EBT_RULES; ++i)
        if (ebtRules[i].id == id)
            return &ebtRules[i];
    return 0;
}

const char *EbtRuleLabel(uint8_t id, unsigned language)
{
    const struct EbtRule *rule = EbtFindRule(id);
    return rule && language < EBT_LANGUAGES ? rule->label[language] : 0;
}

unsigned EbtCupMatchCount(void)
{
    unsigned total = 0;
    unsigned i;
    for (i = 0; i < EBT_RULES; ++i)
        total += ebtRules[i].divisions * ebtRules[i].rounds;
    return total;
}
