#include "pal/multiplayer_menu_items.h"

typedef struct {
    PalMenuItemMethods base;
    /* Slot +0x24 returns the prior state in the PAL list tables. */
    s32 (*mode)(PalMenuItem *, s32, s32);
} ModeMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x268 - 0x244];
    s32 count;
    s32 ids[64];
    u8 pad36C[8];
    s32 choices[64];
} Menu;

extern s32 func_L00_007697C0(s32 cue);

static inline void setListMode(PalMenuItem *item, s32 mode)
{
    ((ModeMethods *)item->f58)->mode(item, mode, 0);
}

static inline PalMenuItem **menuSlot(PalMenuItem **items, s32 index)
{
    return &items[index];
}

/* Wrap the selection at either end of a list and switch between lists 4 and 5. */
s32 func_L00_0072AA68(Menu *s, s32 input)
{
    PalMultiplayerMenu *menu = &s->menu;
    PalMenuItem **items;
    PalMenuItem **slot;
    PalMenuItem *item;
    PalMenuListMethods *methods;
    s32 current, index, count;

    if ((u32)menu->f230 - 4U >= 2U)
        return 0;

    if (input == 1) {
        items = menu->fB0;
        item = *menuSlot(items, menu->f230);
        if (palMenuListMethods(item)->getValue(item) <= 0) {
            func_L00_007697C0(5);
            slot = menuSlot(items, menu->f230);
            item = *slot;
            methods = palMenuListMethods(item);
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
        index = palMenuListMethods(item)->getValue(item);
        item = *menuSlot(items, menu->f230);
        count = palMenuListMethods(item)->getCount(item);
        if (index == count - 1) {
            func_L00_007697C0(5);
            current = menu->f230;
            item = *menuSlot(items, current);
            palMenuListMethods(item)->setValue(item, 0);
            return 1;
        }
    }

    if (menu->f230 == 5) {
        if (s->count > 0) {
            if (input == 3) {
                func_L00_007697C0(174);
                setListMode(menu->fB0[4], 4);
                func_L00_0071F750(menu, 4, 0);
                return 1;
            }
            setListMode(menu->fB0[4], 2);
        }
    } else if (menu->f230 == 4) {
        if (input == 4) {
            func_L00_007697C0(174);
            setListMode(menu->fB0[5], 4);
            func_L00_0071F750(menu, 5, 0);
            return 1;
        }
        setListMode(menu->fB0[5], 2);
    }
    return 0;
}
