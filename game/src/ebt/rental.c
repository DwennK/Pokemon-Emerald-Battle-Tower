#include "global.h"
#include "ebt_settings.h"
#include "ebt_ui.h"
#include "ebt_event.h"
#include "ebt_archive.h"
#include "constants/moves.h"
#include "pokemon.h"

enum { ACTION_VIEW, ACTION_GEAR, ACTION_SWAP, ACTION_REPLACE, ACTION_REMOVE, ACTION_COUNT };
enum { FILTER_SORT, FILTER_TYPE, FILTER_VALID, FILTER_CLEAR, FILTER_APPLY, FILTER_COUNT };
EWRAM_DATA static struct Pokemon sSample = {0};

static u16 CurrentId(void)
{
    return EBT_ID(UI.rule, UI.number);
}

static u8 Count(void)
{
    u8 i, count = 0;
    for (i = 0; i < EBT_ROSTER; i++)
        if (SLOT(i).setId)
            count++;
    return count;
}

static u8 TypeFilter(void)
{
    u8 type = UI.filter - 1;
    return type >= TYPE_MYSTERY ? type + 1 : type;
}

// Counting sort, with dex number as the stable tie breaker. Unavailable
// rentals have no level and sort last when showing every species.
static u8 SortKey(u16 number)
{
    const struct EbtSet *set;
    if (UI.sort == 2)
        return gSpeciesInfo[gEbtSpecies[number]].types[0];
    set = EbtGetSet(EBT_ID(UI.rule,number));
    return set ? set->level : 101;
}

static void SortList(void)
{
    u16 ends[102] = {0};
    u16 numbers[EBT_DEX];
    u16 i;
    for (i = 0; i < UI.count; i++)
    {
        numbers[i] = UI.list[i];
        ends[SortKey(numbers[i])]++;
    }
    for (i = 1; i < ARRAY_COUNT(ends); i++)
        ends[i] += ends[i-1];
    for (i = UI.count; i; i--)
    {
        u16 n = numbers[i-1];
        UI.list[--ends[SortKey(n)]] = n;
    }
}

void UiList(u16 number)
{
    u16 i;
    u16 index = UI.sort == 1 ? 1 + EBT_LANGUAGE : 0;
    u16 best = EBT_DEX + 1;
    UI.count = UI.pos = 0;
    for (i = 0; i < EBT_DEX; i++)
    {
        u16 n = gEbtIndex[index][i];
        u16 sp = gEbtSpecies[n];
        u16 diff = n > number ? n - number : number - n;
        if (UI.showAll == 2 && EbtMember(&GROUP, EBT_ID(UI.rule, n)) == EBT_ROSTER)
            continue;
        if (!UI.showAll && !EbtGetSet(EBT_ID(UI.rule, n)))
            continue;
        if (UI.filter && gSpeciesInfo[sp].types[0] != TypeFilter()
                      && gSpeciesInfo[sp].types[1] != TypeFilter())
            continue;
        if (diff < best)
        {
            UI.pos = UI.count;
            best = diff;
        }
        UI.list[UI.count++] = n;
    }
    if (UI.count)
    {
        UI.number = UI.list[UI.pos];
        if (UI.sort >= 2)
        {
            SortList();
            for (i = 0; i < UI.count; i++)
                if (UI.list[i] == UI.number)
                    UI.pos = i;
        }
        if (!number)
        {
            UI.pos = 0;
            UI.number = UI.list[0];
        }
    }
    UiScene(ST_LIST);
}

void EbtOpenRental(void)
{
    UI.start = 0;
    UI.target = EBT_ROSTER;
    UI.sort = PREF(SORT);
    UiList(PREF(POSITION) && UI.count ? UI.number : 0);
    UiOpen(ST_LIST);
}

void EbtOpenGear(void)
{
    UI.start = 0;
    UI.target = EBT_ROSTER;
    UiList(UI.number);
    UiOpen(ST_ROSTER);
}

static u16 FirstRow(u16 pos, u16 count)
{
    if (pos < 3 || count < 7)
        return 0;
    return pos + 3 >= count ? count - 6 : pos - 2;
}

static void DrawList(void)
{
    u16 first = FirstRow(UI.pos, UI.count);
    u8 i;
    u16 sp = gEbtSpecies[UI.number];
    const struct EbtSet *active = EbtGetSet(CurrentId());
    UiBegin(L(RENT), NULL, UI.target < EBT_ROSTER ? L(REPLACE_HINT) : L(RENT_HINT));
    UiPrint(112, 1, I_MINT, UI.filter ? EbtType(TypeFilter()) : EbtRuleName(UI.rule));
    UiRatio(235, 1, I_SAND, UI.count ? UI.pos + 1 : 0, UI.count);
    if (!UI.count)
    {
        UiCenter(120, 45, I_SAND, L(EMPTY));
        UiCenter(120, 63, I_MINT, L(FILTER_HELP));
    }
    else
    {
        for (i = 0; i < 6 && i + first < UI.count; i++)
        {
            u16 number = UI.list[i + first];
            u16 id = EBT_ID(UI.rule, number);
            const struct EbtSet *s = EbtGetSet(id);
            bool8 focus = i + first == UI.pos;
            u8 pos = EbtMember(&GROUP, id);
            u8 y = 18 + i * 15;
            u8 color = focus ? I_INK : !s ? I_GRAY : pos < EBT_ROSTER ? I_MINT : I_WHITE;
            u8 digits[4];
            UiCard(2, y, 137, 14, focus ? I_GOLD : i & 1 ? I_DARK : I_ROW);
            ConvertIntToDecimalStringN(digits, number, STR_CONV_MODE_LEADING_ZEROS, 3);
            UiPrint(6, y, focus ? I_INK : I_GRAY, digits);
            UiPrint(31, y, color, EbtName(gEbtSpecies[number]));
            if (pos < EBT_ROSTER)
            {
                UiBox(96, y + 2, 11, 11, I_MINT);
                UiNumber(104, y - 1, I_INK, pos + 1);
            }
            if (s)
                UiNumber(134, y, color, s->level);
            else
                UiRight(134, y, focus ? I_INK : I_RED, L(DASH));
        }
        UiBox(141, 19, 2, 87, I_ROW);
        UiBox(141, 19 + (UI.count > 1 ? (UI.pos * 75) / (UI.count - 1) : 0), 2, 12, I_MINT);
        UiCard(146, 19, 91, 87, I_CYAN);
        UiBox(148, 21, 87, 67, I_ICE);
        UiBox(148, 77, 87, 11, I_MINT);
        UiBox(150, 78, 83, 1, I_ICE);
        UiMon(sp, active ? active->personality : 0, 192, 55);
        if (active)
            UiTypes(sp, 151, 89, 84, I_WHITE);
        else
            UiCenter(191, 89, I_SAND, L(RESTRICTED));
    }
    UiRibbon(UI.target < EBT_ROSTER ? UI.target : EbtMember(&GROUP, CurrentId()));
}

static void DrawFilters(void)
{
    u8 i;
    static const u16 ids[] = {ET_SORT, ET_TYPE, ET_SHOW, ET_RESET, ET_APPLY};
    UiBegin(L(FILTER), EbtRuleName(UI.rule), L(MENU_HINT));
    for (i = 0; i < FILTER_COUNT; i++)
    {
        u8 y = 22 + i * 17;
        u8 color = UI.cursor == i ? I_INK : I_MINT;
        UiOption(9, y, 222, UI.cursor == i, EbtText(ids[i]));
        if (i == FILTER_SORT)
            UiRight(222, y, color, EbtSortLabel(UI.sort));
        else if (i == FILTER_TYPE)
            UiRight(222, y, color, UI.filter ? EbtType(TypeFilter()) : L(ALL));
        else if (i == FILTER_VALID)
            UiRight(222, y, color, UI.showAll == 2 ? L(TEAM) : UI.showAll ? L(ALL) : L(ALLOWED));
    }
    UiRibbon(UI.target);
}

static void DrawIdentity(const struct EbtSet *s, u8 pos)
{
    u8 ability = GetAbilityBySpecies(s->speciesId, s->abilitySlot);
    UiCard(4, 19, 75, 69, I_ICE);
    UiBox(5, 76, 73, 9, I_MINT);
    UiMon(s->speciesId, s->personality, 41, 53);
    UiTypes(s->speciesId, 86, 18, 110, I_MINT);
    UiPrint(191, 18, I_GRAY, L(LV));
    UiNumber(233, 18, I_SAND, s->level);
    UiPrint(86, 36, I_GRAY, L(NATURE));
    UiRight(233, 36, I_WHITE, EbtNature(s->nature));
    UiPrint(86, 53, I_GRAY, L(ABILITY));
    UiRight(233, 53, I_WHITE, EbtAbilityName(ability));
    UiPrint(86, 70, I_GRAY, L(ITEM));
    UiRight(233, 70, I_SAND, EbtItemName(pos < EBT_ROSTER ? SLOT(pos).itemId : 0));
    UiFit(5, 91, 231, I_ICE, EbtAbilityTip(ability));
}

static void DrawStats(const struct EbtSet *s, u8 pos)
{
    u8 i;
    static const u16 labels[] = {ET_HP, ET_ATTACK, ET_DEFENSE, ET_SPEED, ET_SPATTACK, ET_SPDEFENSE};
    EbtCreateMon(&sSample, s->id, pos < EBT_ROSTER ? SLOT(pos).itemId : 0);
    for (i = 0; i < 6; i++)
    {
        u8 x = 5 + (i / 3) * 117;
        u8 y = 21 + (i % 3) * 29;
        u16 value = GetMonData(&sSample, MON_DATA_MAX_HP + i);
        u8 w = min(102, value * 102 / (s->level * 3 + 25));
        u8 color = I_MINT;
        if (i && s->nature / 5 != s->nature % 5)
        {
            if (s->nature / 5 + 1 == i)
                color = I_GOLD;
            if (s->nature % 5 + 1 == i)
                color = I_RED;
        }
        UiCard(x, y, 112, 26, I_ROW);
        UiPrint(x + 5, y + 1, I_WHITE, EbtText(labels[i]));
        UiNumber(x + 106, y + 1, color, value);
        UiBox(x + 5, y + 18, 102, 4, I_INK);
        if (w)
            UiBox(x + 5, y + 18, w, 4, color);
    }
}

static void DrawMoves(const struct EbtSet *s)
{
    u8 i;
    u16 move = s->moves[UI.move];
    u8 power = EbtMovePower(s, move);
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (s->moves[i])
            UiOption(4, 20 + i * 17, 119, UI.move == i, EbtMoveName(s->moves[i]));
        else
            UiPrint(18,20+i*17,I_GRAY,L(DASH));
    }
    UiCard(127, 20, 109, 66, I_ROW);
    if (move)
    {
        UiCenter(181, 21, I_MINT, EbtType(EbtMoveType(s, move)));
        UiPrint(132, 37, I_GRAY, L(POWER));
        UiPrint(132, 53, I_GRAY, L(ACCURACY));
        UiPrint(132, 69, I_GRAY, L(PP));
        if (power > 1)
            UiNumber(228, 37, I_WHITE, power);
        else
            UiRight(228, 37, I_WHITE, L(DASH));
        if (gBattleMoves[move].accuracy)
            UiNumber(228, 53, I_WHITE, gBattleMoves[move].accuracy);
        else
            UiRight(228, 53, I_WHITE, L(DASH));
        UiNumber(228, 69, I_WHITE, gBattleMoves[move].pp);
        UiFit(5, 91, 230, I_ICE, EbtMoveTip(move));
    }
}

static void DrawDetails(void)
{
    const struct EbtSet *s = EbtGetSet(UI.viewed);
    u8 pos = EbtMember(&GROUP, UI.viewed);
    const u8 *hint = UI.from != ST_LIST ? L(VIEW_HINT) : pos < EBT_ROSTER ? L(EDIT_HINT) :
                     UI.target < EBT_ROSTER ? L(REPL_HINT) : L(STATS_HINT);
    UiBegin(EbtName(s->speciesId), EbtText(ET_INFO + UI.page), hint);
    UiPrint(107, 1, I_GRAY, L(DEX));
    UiNumber(144, 1, I_ICE, EBT_NUMBER(s->id));
    if (UI.page == 0)
        DrawIdentity(s, pos);
    else if (UI.page == 1)
        DrawStats(s, pos);
    else
        DrawMoves(s);
    UiRibbon(pos == EBT_ROSTER ? UI.target : pos);
}

static void DrawGroup(void)
{
    u8 i;
    const struct EbtSet *s = MEMBER(UI.slot);
    const u8 *hint = UI.scene == ST_SHIFT ? L(SWAP_HINT) : UI.scene == ST_REPLACE ? L(REPLACE_HINT) :
                     UI.scene == ST_ACTION ? L(MENU_HINT) : UI.start ? L(TEAM_HINT) : L(TEAM_FREE_HINT);
    UiBegin(L(TEAM), EbtRuleName(UI.rule), hint);
    for (i = 0; i < EBT_ROSTER; i++)
    {
        const struct EbtSet *m = MEMBER(i);
        u8 y = 18 + i * 15;
        bool8 on = i == UI.slot;
        u8 color = on ? I_INK : I_WHITE;
        UiCard(3, y, 125, 14, on ? I_GOLD : UI.scene == ST_SHIFT && i == UI.step ? I_TEAL : I_ROW);
        UiNumber(14, y, on ? I_INK : I_MINT, i + 1);
        UiPrint(21, y, color, m ? EbtName(m->speciesId) : L(SLOT));
        if (m)
            UiNumber(122, y, color, m->level);
    }
    if (UI.scene == ST_ACTION)
    {
        static const u16 actions[] = {ET_SEE, ET_ITEM, ET_MOVE, ET_REPLACE, ET_REMOVE};
        for (i = 0; i < ACTION_COUNT; i++)
            UiOption(131, 21 + i * 17, 106, i == UI.cursor, EbtText(actions[i]));
    }
    else
    {
        UiCard(132, 19, 104, 87, I_ROW);
        if (s)
        {
            UiMon(s->speciesId, s->personality, 184, 53);
            UiCenter(184, 89, I_SAND, EbtItemName(SLOT(UI.slot).itemId));
        }
        else
        {
            UiCenter(184, 48, I_MINT, L(ADD));
            UiRatio(194, 66, I_WHITE, Count(), 6);
        }
    }
    UiRibbon(UI.slot);
}

static void DrawGear(void)
{
    u8 first = FirstRow(UI.gear, ebtGearCount);
    u8 i;
    u16 item = ebtGear[UI.gear].item;
    u8 owner = EbtItemOwner(&GROUP, item);
    bool8 swap = owner < EBT_ROSTER && owner != UI.slot;
    bool8 valid = EbtAllowed(item, MEMBER(UI.slot)->speciesId)
               && (!swap || EbtAllowed(SLOT(UI.slot).itemId, MEMBER(owner)->speciesId));
    UiBegin(L(ITEMS), EbtText(ET_GEAR_GROUP0 + ebtGear[UI.gear].category), swap ? L(GEAR_SWAP) : L(GEAR_HINT));
    for (i = 0; i < 6; i++)
    {
        u16 id = ebtGear[first + i].item;
        u8 pos = EbtItemOwner(&GROUP, id);
        u8 y = 18 + 15 * i;
        UiOption(3, y, 123, UI.gear == first + i, EbtItemName(id));
        if (pos < EBT_ROSTER)
            UiNumber(121, y, UI.gear == first + i ? I_INK : I_SAND, pos + 1);
    }
    UiCard(130, 19, 106, 87, I_ROW);
    UiCenter(183, 21, I_MINT, EbtName(MEMBER(UI.slot)->speciesId));
    UiCenter(183, 36, I_GRAY, L(HELD));
    UiCenter(183, 50, I_WHITE, EbtItemName(SLOT(UI.slot).itemId));
    UiBox(138, 68, 89, 1, I_BLUE);
    UiCenter(183, 71, valid ? I_MINT : I_RED, valid ? swap ? L(SWAP) : L(AVAILABLE) : L(INVALID));
    if (swap)
        UiCenter(183, 87, I_SAND, EbtName(MEMBER(owner)->speciesId));
    UiFit(5, 118, 230, I_ICE, EbtItemTip(item));
}

static void DrawReady(void)
{
    const struct EbtRule *rule = EbtFindRule(UI.rule);
    u32 mask = EbtTrioMask(&GROUP, UI.rule, 0);
    u8 count = 0;
    while (mask)
    {
        count += mask & 1;
        mask >>= 1;
    }
    UiBegin(L(READY), EbtRuleName(UI.rule), L(OK_HINT));
    UiCard(6, 24, 228, 75, I_ROW);
    UiPrint(18, 30, I_GRAY, L(TRIOS));
    UiRatio(221, 30, I_WHITE, count, 20);
    UiPrint(18, 49, I_GRAY, L(CAP));
    if (rule->levelSumLimit)
        UiNumber(221, 49, I_WHITE, rule->levelSumLimit);
    else
        UiRight(221, 49, I_WHITE, L(INFINITE));
    UiOption(29, 73, 182, TRUE, L(ROSTER_OK));
    UiRibbon(EBT_ROSTER);
}

void UiRentalDraw(void)
{
    switch (UI.scene)
    {
    case ST_LIST: DrawList(); break;
    case ST_FILTER: DrawFilters(); break;
    case ST_CARD: DrawDetails(); break;
    case ST_EQUIP: DrawGear(); break;
    case ST_READY: DrawReady(); break;
    default: DrawGroup(); break;
    }
}

static void Details(u16 id)
{
    UI.viewed = id;
    UI.page = UI.move = 0;
    UI.from = UI.scene;
    UiScene(ST_CARD);
}

static void CheckReady(void)
{
    u8 check = EbtCheckGroup(&GROUP, UI.rule, TRUE);
    if (check)
        UiError(check);
    else
        UiScene(ST_READY);
}

static void ListInput(void)
{
    s16 delta = UiVertical();
    s16 page = UiShoulders();
    if (KEY(B_BUTTON))
    {
        if (UI.target < EBT_ROSTER || UI.start)
        {
            UI.target = EBT_ROSTER;
            UiScene(ST_ROSTER);
        }
        else
            UiExit();
    }
    else if (KEY(SELECT_BUTTON))
    {
        UI.cursor = 0;
        UI.old = UI.showAll | (UI.filter << 2);
        UI.step = UI.sort;
        UiScene(ST_FILTER);
    }
    else if (KEY(START_BUTTON))
    {
        UI.target = EBT_ROSTER;
        UiScene(ST_ROSTER);
    }
    else if (KEY(A_BUTTON) && UI.count)
    {
        if (!EbtGetSet(CurrentId()))
            UiError(EBT_EXCLUDED);
        else
            Details(CurrentId());
    }
    else if (UI.count)
    {
        s16 next;
        if (JOY_HELD(DPAD_UP | DPAD_DOWN))
        {
            if (UI.held < 120)
                UI.held++;
            if (PREF(SCROLL) == 2 && UI.held > 12 && !(UI.held & 1))
                delta = (JOY_HELD(DPAD_UP) ? -1 : 1) * (UI.held >= 45 ? 4 : 1);
            else if (PREF(SCROLL) == 1 && UI.held > 35 && (UI.held & 3) == 0)
                delta = (JOY_HELD(DPAD_UP) ? -1 : 1) * (UI.held >= 88 ? 3 : 1);
        }
        else
            UI.held = 0;
        if (!page)
            page = UiHorizontal();
        if (!delta && !page)
            return;
        next = UI.pos + (page ? 6 * page : delta);
        if (next < 0)
            next = UI.pos == 0 ? UI.count - 1 : 0;
        if (next >= UI.count)
            next = UI.pos == UI.count - 1 ? 0 : UI.count - 1;
        UI.pos = next;
        UI.number = UI.list[next];
        UiRedraw();
    }
}

static void FilterInput(void)
{
    s8 v = UiVertical(), h = UiHorizontal();
    if (KEY(B_BUTTON))
    {
        UI.filter = UI.old >> 2;
        UI.sort = UI.step;
        UI.showAll = UI.old & 3;
        UiScene(ST_LIST);
    }
    else if (KEY(START_BUTTON | SELECT_BUTTON) || (KEY(A_BUTTON) && UI.cursor == FILTER_APPLY))
        UiList(UI.number);
    else if (v)
    {
        UI.cursor = UiNext(UI.cursor, v, FILTER_COUNT);
        UiRedraw();
    }
    else if (h || KEY(A_BUTTON))
    {
        if (UI.cursor == FILTER_TYPE)
            UI.filter = UiNext(UI.filter, h ? h : 1, NUMBER_OF_MON_TYPES);
        else if (UI.cursor == FILTER_SORT)
            UI.sort = UiNext(UI.sort, h ? h : 1, 4);
        else if (UI.cursor == FILTER_VALID)
            UI.showAll = UiNext(UI.showAll, h ? h : 1, 3);
        else if (UI.cursor == FILTER_CLEAR && KEY(A_BUTTON))
            UI.filter = UI.sort = UI.showAll = 0;
        UiRedraw();
    }
}

static void Assign(u8 pos)
{
    struct EbtRoster next = GROUP;
    u8 check;
    next.slots[pos].setId = UI.viewed;
    if (!EbtAllowed(next.slots[pos].itemId, EbtGetSet(UI.viewed)->speciesId))
        next.slots[pos].itemId = 0;
    check = EbtCheckGroup(&next, UI.rule, FALSE);
    if (check)
    {
        UiError(check);
        return;
    }
    GROUP = next;
    UI.slot = pos;
    UI.target = EBT_ROSTER;
    UiScene(Count() == EBT_ROSTER ? ST_ROSTER : ST_LIST);
}

static void CardInput(void)
{
    s8 delta = UiShoulders();
    if (!delta)
        delta = UiHorizontal();
    if (KEY(B_BUTTON))
        UiScene(UI.from);
    else if (KEY(A_BUTTON))
    {
        u8 existing = EbtMember(&GROUP, UI.viewed);
        if (UI.from != ST_LIST)
            UiScene(UI.from);
        else if (existing < EBT_ROSTER)
        {
            if (UI.target < EBT_ROSTER)
                UiError(EBT_DUPLICATE);
            else
            {
                UI.slot = existing;
                UI.cursor = ACTION_GEAR;
                UiScene(ST_ACTION);
            }
        }
        else if (UI.target < EBT_ROSTER)
        {
            UI.slot = UI.target;
            if (SLOT(UI.slot).setId)
                UiAsk(ET_REPLACE_ASK, ST_CARD);
            else
                Assign(UI.slot);
        }
        else if (Count() == EBT_ROSTER)
        {
            UI.slot = 0;
            UiScene(ST_REPLACE);
        }
        else
        {
            u8 i;
            for (i = 0; i < EBT_ROSTER; i++)
                if (!SLOT(i).setId)
                    break;
            Assign(i);
        }
    }
    else if (delta)
    {
        UI.page = UiNext(UI.page, delta, 3);
        UiRedraw();
    }
    else if (UiVertical() && UI.page == 2)
    {
        u8 count = MAX_MON_MOVES;
        const struct EbtSet *set = EbtGetSet(UI.viewed);
        while (count > 1 && !set->moves[count-1])
            count--;
        UI.move = UiNext(UI.move, UiVertical(), count);
        UiRedraw();
    }
}

static void GroupInput(void)
{
    s8 v = UiVertical();
    if (!v)
        v = UiHorizontal();
    if (KEY(B_BUTTON))
    {
        if (UI.scene == ST_SHIFT)
        {
            UI.slot = UI.step;
            UiScene(ST_ROSTER);
        }
        else if (UI.scene == ST_REPLACE)
            UiScene(ST_CARD);
        else if (UI.start)
            UiEventHome();
        else
            UiScene(ST_LIST);
    }
    else if (UiShoulders() && !UI.start && UI.scene == ST_ROSTER)
    {
        UI.rule = 1 + UiNext(UI.rule - 1, UiShoulders(), EBT_RULES);
        UI.slot = 0;
        UI.target = EBT_ROSTER;
        UiList(UI.number);
        UiScene(ST_ROSTER);
    }
    else if (v)
    {
        UI.slot = UiNext(UI.slot, v, EBT_ROSTER);
        UiRedraw();
    }
    else if (KEY(A_BUTTON))
    {
        if (UI.scene == ST_SHIFT)
        {
            struct EbtSlot temp = SLOT(UI.slot);
            SLOT(UI.slot) = SLOT(UI.step);
            SLOT(UI.step) = temp;
            UiScene(ST_ROSTER);
        }
        else if (UI.scene == ST_REPLACE)
            UiAsk(ET_REPLACE_ASK, ST_REPLACE);
        else if (SLOT(UI.slot).setId)
        {
            UI.cursor = 0;
            UiScene(ST_ACTION);
        }
        else
        {
            UI.target = UI.slot;
            if (UI.showAll == 2)
            {
                UI.showAll = 0;
                UiList(UI.number);
            }
            else
                UiScene(ST_LIST);
        }
    }
    else if (KEY(SELECT_BUTTON) && UI.scene == ST_ROSTER)
        UiModelOpen();
    else if (KEY(START_BUTTON) && UI.scene == ST_ROSTER)
        CheckReady();
}

static void ActionInput(void)
{
    if (KEY(B_BUTTON))
        UiScene(ST_ROSTER);
    else if (UiVertical())
    {
        UI.cursor = UiNext(UI.cursor, UiVertical(), ACTION_COUNT);
        UiRedraw();
    }
    else if (KEY(A_BUTTON))
    {
        switch (UI.cursor)
        {
        case ACTION_VIEW:
            Details(SLOT(UI.slot).setId);
            break;
        case ACTION_GEAR:
            UI.gear = EbtGetGear(SLOT(UI.slot).itemId) - ebtGear;
            UiScene(ST_EQUIP);
            break;
        case ACTION_SWAP:
            UI.step = UI.slot;
            UiScene(ST_SHIFT);
            break;
        case ACTION_REPLACE:
            UI.target = UI.slot;
            if (UI.showAll == 2)
            {
                UI.showAll = 0;
                UiList(UI.number);
            }
            else
                UiScene(ST_LIST);
            break;
        case ACTION_REMOVE:
            UiAsk(ET_REMOVE_ASK, ST_ACTION);
            break;
        }
    }
}

static void Equip(void)
{
    u8 check = EbtEquip(&GROUP, UI.rule, UI.slot, ebtGear[UI.gear].item);
    if (check)
    {
        UiScene(ST_EQUIP);
        UiError(check);
    }
    else
        UiScene(ST_ROSTER);
}

static void GearInput(void)
{
    s8 delta = UiShoulders();
    if (!delta)
        delta = UiHorizontal();
    if (KEY(B_BUTTON))
        UiScene(ST_ACTION);
    else if (KEY(A_BUTTON))
    {
        u16 item = ebtGear[UI.gear].item;
        u8 owner = EbtItemOwner(&GROUP, item);
        if (!EbtAllowed(item, MEMBER(UI.slot)->speciesId)
            || (owner < EBT_ROSTER && !EbtAllowed(SLOT(UI.slot).itemId, MEMBER(owner)->speciesId)))
            UiError(EBT_WRONG_ITEM);
        else if (owner < EBT_ROSTER && owner != UI.slot && EbtFindRule(UI.rule)->uniqueItems)
            UiAsk(ET_SWAP_ASK, ST_EQUIP);
        else
            Equip();
    }
    else if (delta)
    {
        u8 cat = UiNext(ebtGear[UI.gear].category, delta, 7);
        for (UI.gear = 0; UI.gear < ebtGearCount - 1; UI.gear++)
            if (ebtGear[UI.gear].category == cat)
                break;
        UiRedraw();
    }
    else if (UiVertical())
    {
        UI.gear = UiNext(UI.gear, UiVertical(), ebtGearCount);
        UiRedraw();
    }
}

void UiReady(void)
{
    if (UI.start)
        UiBeginRun();
    else
        UiExit();
}

void UiRentalInput(void)
{
    switch (UI.scene)
    {
    case ST_LIST: ListInput(); break;
    case ST_FILTER: FilterInput(); break;
    case ST_CARD: CardInput(); break;
    case ST_ROSTER:
    case ST_SHIFT:
    case ST_REPLACE: GroupInput(); break;
    case ST_ACTION: ActionInput(); break;
    case ST_EQUIP: GearInput(); break;
    case ST_CONFIRM:
        if (KEY(A_BUTTON))
        {
            if (UI.notice == ET_REMOVE_ASK)
            {
                SLOT(UI.slot).setId = SLOT(UI.slot).itemId = 0;
                if (UI.showAll == 2)
                    UiList(UI.number);
                UiScene(ST_ROSTER);
            }
            else if (UI.notice == ET_SWAP_ASK)
                Equip();
            else
                Assign(UI.slot);
        }
        break;
    case ST_READY:
        if (KEY(B_BUTTON))
            UiScene(ST_ROSTER);
        else if (KEY(A_BUTTON | START_BUTTON))
            UiReady();
        break;
    }
}
