/* Check the target layout with the same compiler as the reference. */
#include "ebt/battle_bridge.h"
#include "ebt/rentals.h"

#define CHECK_SIZE(name, bytes) typedef char check_##name[(sizeof(struct name) == (bytes)) ? 1 : -1]
CHECK_SIZE(EbtSlot, 4);
CHECK_SIZE(EbtRoster, 24);
CHECK_SIZE(EbtOrder, 4);
CHECK_SIZE(EbtRun, 40);
CHECK_SIZE(EbtRule, 20);
CHECK_SIZE(EbtSet, 32);
CHECK_SIZE(EbtPublicTeam, 48);
CHECK_SIZE(EbtBattleRequest, 36);
CHECK_SIZE(EbtBattleResult, 8);
