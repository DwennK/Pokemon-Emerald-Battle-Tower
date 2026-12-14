#ifndef EBT_SELECTION_H
#define EBT_SELECTION_H
#include "ebt/rentals.h"
#include "ebt/preview.h"

enum { EBT_DEX = 386, EBT_SET_MAX = EBT_DEX * EBT_RULES };
enum EbtCheck { EBT_LEGAL, EBT_INCOMPLETE, EBT_EXCLUDED, EBT_DUPLICATE,
                EBT_WRONG_ITEM, EBT_SAME_ITEM, EBT_NO_TRIO, EBT_BAD_SLOT };
struct EbtEquipment {
    uint16_t item, allowed[2];
    uint8_t category;
};

extern const struct EbtSet ebtSets[EBT_SET_MAX + 1];
extern const struct EbtEquipment ebtGear[];
extern const uint16_t ebtGearCount;
extern const uint8_t ebtTriples[20];

const struct EbtSet *EbtGetSet(uint16_t id);
const struct EbtEquipment *EbtGetGear(uint16_t item);
uint8_t EbtAllowed(uint16_t item, uint16_t species);
uint8_t EbtItemOwner(const struct EbtRoster *group, uint16_t item);
uint8_t EbtEquip(struct EbtRoster *group, uint8_t rule, uint8_t pos, uint16_t item);
uint8_t EbtMember(const struct EbtRoster *group, uint16_t setId);
uint8_t EbtCheckGroup(const struct EbtRoster *group, uint8_t rule, uint8_t requireFull);
uint32_t EbtTriplesForLevels(const uint8_t *levels, uint8_t cap, uint8_t required);
uint32_t EbtTrioMask(const struct EbtRoster *group, uint8_t rule, uint8_t required);
uint8_t EbtChoose(const struct EbtRoster *group, uint8_t rule, struct EbtOrder *order, uint8_t count, uint8_t pos);
uint8_t EbtOrderValid(const struct EbtRoster *group, uint8_t rule, const struct EbtOrder *order);
#endif
