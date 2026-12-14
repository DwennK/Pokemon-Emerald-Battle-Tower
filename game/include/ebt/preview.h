#ifndef EBT_PREVIEW_H
#define EBT_PREVIEW_H

#include "ebt/competition.h"

/* Do not expose set IDs, ranks or an engine party to the other side. */
struct EbtVisibleMember {
    uint16_t speciesId, itemId;
    uint8_t level, types[2];
};

struct EbtPublicTeam {
    struct EbtVisibleMember members[EBT_ROSTER];
};

struct EbtOrder {
    uint8_t indices[EBT_ACTIVE]; /* zero based, lead first */
};

#endif
