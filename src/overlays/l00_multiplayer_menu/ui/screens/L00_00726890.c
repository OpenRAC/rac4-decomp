#include "common.h"
#include "names/levels.h"

typedef struct MenuItem MenuItem;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(MenuItem *);
    u8 pad14[8];
    void (*f1C)(MenuItem *);
    void (*f20)(MenuItem *, s32, s32);
} ItemMethods;

struct MenuItem {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    ItemMethods *f58;
};

typedef struct {
    ItemMethods base;
    u8 pad24[0x94 - 0x24];
    s32 (*getCount)(MenuItem *);
    u8 pad98[0xC];
    void (*setValue)(MenuItem *, s32);
    s32 (*getValue)(MenuItem *);
} ListMethods;

static inline ListMethods *listMethods(MenuItem *item)
{
    return (ListMethods *)item->f58;
}

typedef struct {
    u8 pad00[0xB0];
    MenuItem *fB0[(0x230 - 0xB0) / 4];
    s32 f230;
} MenuView;

extern s32 mp_screen_set_selection(MenuView *menu, s32 index, s32 reason);

typedef struct {
    ItemMethods base;
    /* Slot +0x24 returns the prior state in the list tables. */
    s32 (*mode)(MenuItem *, s32, s32);
} ModeMethods;

typedef struct {
    MenuView menu;
    u8 pad234[0x268 - 0x234];
    s32 sent_count;
    s32 ids[64];
    u8 pad36C[8];
    s32 choices[64];
} Menu;

extern s32 func_L00_007647B0(s32 cue);

static inline void setListMode(MenuItem *item, s32 mode)
{
    ((ModeMethods *)item->f58)->mode(item, mode, 0);
}

static inline MenuItem **menuSlot(MenuItem **items, s32 index)
{
    return &items[index];
}

/* Wraps the selection at the ends of the two lists and moves the focus between them with left
   and right. Returns 1 when it handles the input. */
s32 func_L00_00726890(Menu *screen, s32 input)
{
    MenuView *menu = &screen->menu;
    MenuItem **items;
    MenuItem **slot;
    MenuItem *item;
    ListMethods *methods;
    s32 current, index, count;

    if ((u32)menu->f230 - 4U >= 2U)
        return 0;

    if (input == 1) {
        items = menu->fB0;
        item = *menuSlot(items, menu->f230);
        if (listMethods(item)->getValue(item) <= 0) {
            func_L00_007647B0(5);
            slot = menuSlot(items, menu->f230);
            item = *slot;
            methods = listMethods(item);
            count = methods->getCount(item);
            /* Keep the methods but reload the item after getCount. */
            methods->setValue(*slot, count - 1);
            return 1;
        }
    }

    if (input == 2) {
        items = menu->fB0;
        current = menu->f230;
        item = *menuSlot(items, current);
        index = listMethods(item)->getValue(item);
        item = *menuSlot(items, menu->f230);
        count = listMethods(item)->getCount(item);
        if (index == count - 1) {
            func_L00_007647B0(5);
            current = menu->f230;
            item = *menuSlot(items, current);
            listMethods(item)->setValue(item, 0);
            return 1;
        }
    }

    if (menu->f230 == 5) {
        if (screen->sent_count > 0) {
            if (input == 3) {
                func_L00_007647B0(174);
                setListMode(menu->fB0[4], 4);
                mp_screen_set_selection(menu, 4, 0);
                return 1;
            }
            setListMode(menu->fB0[4], 2);
        }
    } else if (menu->f230 == 4) {
        if (input == 4) {
            func_L00_007647B0(174);
            setListMode(menu->fB0[5], 4);
            mp_screen_set_selection(menu, 5, 0);
            return 1;
        }
        setListMode(menu->fB0[5], 2);
    }
    return 0;
}
