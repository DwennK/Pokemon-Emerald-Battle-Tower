#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "ebt/competition.h"

int main(void)
{
    const unsigned limits[EBT_RULES][4] = {
        {15, 20, 50, 1}, {25, 30, 80, 1}, {50, 55, 155, 4}, {100, 100, 0, 4}
    };
    for (unsigned i = 0; i < EBT_RULES; ++i) {
        const struct EbtRule *rule = EbtFindRule(i + 1);
        assert(rule && rule->minLevel == limits[i][0] && rule->maxLevel == limits[i][1]);
        assert(rule->levelSumLimit == limits[i][2] && rule->divisions == limits[i][3]);
        assert(rule->needsSizePolicy == (rule->id == EBT_SMALL));
        assert(rule->rounds == 8 && rule->initialRetries == 0 && rule->uniqueItems);
        assert(strcmp(EbtRuleLabel(i + 1, EBT_FR), EbtRuleLabel(i + 1, EBT_EN)) != 0);
    }
    assert(EbtCupMatchCount() == 80);
    assert(!EbtFindRule(0) && !EbtFindRule(255));
    assert(!EbtRuleLabel(EBT_LOW, EBT_LANGUAGES) && !EbtRuleLabel(0, EBT_FR));
    assert(!strcmp(EbtRuleLabel(EBT_SUPREME, EBT_FR), "Suprême"));
    assert(!strcmp(EbtRuleLabel(EBT_SUPREME, EBT_EN), "Supreme"));
    puts("PASS: 4 rules, 10 divisions, 80 matches per route, FR/EN");
    return 0;
}
