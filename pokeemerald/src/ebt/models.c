#include "global.h"
#include "ebt_ui.h"
#include "ebt_archive.h"

enum { LOAD, VIEW, RENAME, REPLACE, ERASE, CHOICES };

static const u8 sLetters[2][41] = {
    _("ABCDEFGHIJKLMNOPQRSTUVWXYZÉÈÀÇ0123456789"),
    _("abcdefghijklmnopqrstuvwxyzéèàç0123456789")
};

struct ModelEditor
{
    struct EbtRoster selected;
    u8 pos, action, key, lower, count, name[EBT_MODEL_NAME+1];
};

EWRAM_DATA static struct ModelEditor sBook = {0};

void UiModelOpen(void)
{
    memset(&sBook, 0, sizeof(sBook));
    UiScene(ST_MODELS);
}

static const u8 *Title(void)
{
    return EbtModelName(UI.rule, sBook.pos);
}

static void DrawIcons(void)
{
    u8 i;
    for (i = 0; i < EBT_ROSTER; i++)
    {
        const struct EbtSlot *m = &sBook.selected.slots[i];
        u8 x = 1 + i * 40;
        UiCard(x, 110, 38, 32, I_BAY);
        UiIcon(EbtGetSet(m->setId), x+19, 124, FALSE);
        if (m->itemId)
            UiBox(x+31, 136, 3, 3, I_SAND);
    }
}

static void DrawIndex(void)
{
    u8 i;
    UiBegin(L(MODELS), EbtRuleName(UI.rule), L(MODELS_HINT));
    for (i = 0; i < EBT_MODELS; i++)
    {
        u8 x = i < 5 ? 4 : 122;
        u8 y = 19 + (i % 5)*18;
        bool8 on = i == sBook.pos;
        const u8 *name = EbtModelName(UI.rule,i);
        UiCard(x, y, 114, 16, on ? I_GOLD : name ? I_TEAL : I_ROW);
        UiNumber(x+18, y+1, on ? I_INK : I_ICE, i+1);
        UiBox(x+22, y+3, 1, 10, on ? I_SHADE : I_CYAN);
        UiFit(x+28, y+1, 81, on ? I_INK : name ? I_WHITE : I_GRAY, name ? name : L(FREE_SLOT));
    }
    if (EbtReadModel(UI.rule, sBook.pos, &sBook.selected))
        DrawIcons();
    else
        UiCenter(120, 118, I_MINT, L(MODEL_SAVE));
}

static void DrawActions(void)
{
    u8 i;
    UiBegin(Title(), EbtRuleName(UI.rule), L(MENU_HINT));
    for (i = 0; i < CHOICES; i++)
        UiOption(15, 19 + i*18, 210, sBook.action == i, EbtText(ET_MODEL_READ+i));
    DrawIcons();
}

static void DrawView(void)
{
    u8 i;
    UiBegin(Title(), EbtRuleName(UI.rule), L(BACK_HINT));
    for (i = 0; i < EBT_ROSTER; i++)
    {
        const struct EbtSlot *slot = &sBook.selected.slots[i];
        const struct EbtSet *m = EbtGetSet(slot->setId);
        u8 y = 19 + i*20;
        UiCard(4,y,232,18,i & 1 ? I_DARK : I_ROW);
        UiNumber(18, y+1, I_MINT, i+1);
        UiFit(24, y+1, 81, I_WHITE, EbtName(m->speciesId));
        UiNumber(125, y+1, I_SAND, m->level);
        UiRight(230, y+1, I_ICE, EbtItemName(slot->itemId));
    }
}

static void DrawKeyboard(void)
{
    u8 i;
    UiBegin(L(TEAM_NAME), L(CASE_HINT), L(MODEL_NAME_HINT));
    UiCard(22, 21, 196, 25, I_BAY);
    UiCenter(120, 26, I_SAND, sBook.count ? sBook.name : L(MODEL_INPUT));
    for (i = 0; i < 40; i++)
    {
        bool8 on = sBook.key == i;
        u8 text[2];
        u8 x = 6 + (i % 10)*23;
        u8 y = 49 + (i / 10)*18;
        text[0] = sLetters[sBook.lower][i];
        text[1] = EOS;
        UiCard(x, y, 21, 16, on ? I_GOLD : I_ROW);
        UiCenter(x+10, y+1, on ? I_INK : I_WHITE, text);
    }
    if (!sBook.count)
        UiCenter(120, 124, I_GRAY, L(MODEL_CANCEL));
    else
        UiRatio(229, 124, I_MINT, sBook.count, EBT_MODEL_NAME);
}

void UiModelDraw(void)
{
    switch (UI.scene)
    {
    case ST_MODELS: DrawIndex(); break;
    case ST_MODEL_ACTION: DrawActions(); break;
    case ST_MODEL_VIEW: DrawView(); break;
    case ST_MODEL_NAME: DrawKeyboard(); break;
    }
}

static void Name(bool8 rename)
{
    sBook.key = sBook.lower = sBook.count = 0;
    memset(sBook.name, EOS, sizeof(sBook.name));
    if (rename)
    {
        StringCopy(sBook.name, Title());
        sBook.count = StringLength(sBook.name);
    }
    UiScene(ST_MODEL_NAME);
}

static void Updated(void)
{
    UiNote(ET_MODEL_TIP, ST_MODELS);
}

static void NameInput(void)
{
    if (KEY(B_BUTTON))
    {
        if (sBook.count)
            sBook.name[--sBook.count] = EOS;
        else
            UiScene(Title() ? ST_MODEL_ACTION : ST_MODELS);
    }
    else if (KEY(START_BUTTON))
    {
        if (sBook.count)
        {
            EbtWriteModel(UI.rule, sBook.pos, sBook.name, Title() ? &sBook.selected : &GROUP);
            Updated();
        }
        else
            PlaySE(SE_FAILURE);
        return;
    }
    else if (KEY(SELECT_BUTTON))
        sBook.lower ^= 1;
    else if (KEY(A_BUTTON))
    {
        if (sBook.count < EBT_MODEL_NAME)
            sBook.name[sBook.count++] = sLetters[sBook.lower][sBook.key];
        else
            PlaySE(SE_FAILURE);
    }
    else if (UiHorizontal())
        sBook.key = (sBook.key/10)*10 + UiNext(sBook.key%10, UiHorizontal(), 10);
    else if (UiVertical())
        sBook.key = (sBook.key + 40 + UiVertical()*10) % 40;
    else
        return;
    UiRedraw();
}

static void IndexInput(void)
{
    if (KEY(B_BUTTON))
        UiScene(ST_ROSTER);
    else if (KEY(START_BUTTON))
        UiSave(ST_MODELS);
    else if (KEY(A_BUTTON))
    {
        if (Title())
        {
            if (!EbtReadModel(UI.rule, sBook.pos, &sBook.selected))
                UiNote(ET_MODEL_WRONG, ST_MODELS);
            else
            {
                sBook.action = 0;
                UiScene(ST_MODEL_ACTION);
            }
        }
        else if (EbtCheckGroup(&GROUP, UI.rule, TRUE))
            UiNote(ET_MODEL_NONE, ST_MODELS);
        else
            Name(FALSE);
    }
    else if (UiVertical() || UiHorizontal())
    {
        sBook.pos = UiVertical() ? UiNext(sBook.pos,UiVertical(),EBT_MODELS) : (sBook.pos+5)%10;
        UiRedraw();
    }
}

static void ActionInput(void)
{
    if (KEY(B_BUTTON))
        UiScene(ST_MODELS);
    else if (UiVertical())
    {
        sBook.action = UiNext(sBook.action, UiVertical(), CHOICES);
        UiRedraw();
    }
    else if (KEY(A_BUTTON))
    {
        switch (sBook.action)
        {
        case LOAD: UiAsk(ET_MODEL_LOAD_ASK, ST_MODEL_ACTION); break;
        case VIEW: UiScene(ST_MODEL_VIEW); break;
        case RENAME: Name(TRUE); break;
        case REPLACE:
            if (EbtCheckGroup(&GROUP, UI.rule, TRUE))
                UiNote(ET_MODEL_NONE, ST_MODEL_ACTION);
            else
                UiAsk(ET_MODEL_OVER_ASK, ST_MODEL_ACTION);
            break;
        case ERASE: UiAsk(ET_MODEL_DROP_ASK, ST_MODEL_ACTION); break;
        }
    }
}

static void Confirm(void)
{
    if (!KEY(A_BUTTON))
        return;
    if (UI.notice == ET_MODEL_LOAD_ASK)
    {
        if (!EbtReadModel(UI.rule, sBook.pos, &GROUP))
            UiNote(ET_MODEL_WRONG, ST_MODELS);
        else
        {
            UI.slot = 0;
            UI.target = EBT_ROSTER;
            UiList(EBT_NUMBER(SLOT(0).setId));
            UiScene(ST_ROSTER);
        }
    }
    else if (UI.notice == ET_MODEL_DROP_ASK)
    {
        EbtEraseModel(UI.rule, sBook.pos);
        Updated();
    }
    else if (UI.notice == ET_MODEL_OVER_ASK)
    {
        memset(sBook.name, EOS, sizeof(sBook.name));
        StringCopy(sBook.name, Title());
        EbtWriteModel(UI.rule, sBook.pos, sBook.name, &GROUP);
        Updated();
    }
}

void UiModelInput(void)
{
    switch (UI.scene)
    {
    case ST_MODELS: IndexInput(); break;
    case ST_MODEL_ACTION: ActionInput(); break;
    case ST_MODEL_VIEW:
        if (KEY(A_BUTTON | B_BUTTON))
            UiScene(ST_MODEL_ACTION);
        break;
    case ST_MODEL_NAME: NameInput(); break;
    case ST_CONFIRM: Confirm(); break;
    }
}
